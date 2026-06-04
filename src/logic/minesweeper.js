export const DIFFICULTIES = {
  easy: { key: 'easy', label: 'Easy', width: 9, height: 9, mines: 10 },
  medium: { key: 'medium', label: 'Medium', width: 16, height: 16, mines: 40 },
  hard: { key: 'hard', label: 'Hard', width: 30, height: 16, mines: 99 },
};

export const TILE_STATUS = {
  HIDDEN: 'hidden',
  REVEALED: 'revealed',
  FLAGGED: 'flagged',
};

function makeRandom(seed) {
  let value = seed || Math.floor(Math.random() * 2147483647);
  return () => {
    value = (value * 48271) % 2147483647;
    return (value - 1) / 2147483646;
  };
}

function makeTile(index) {
  return {
    id: index,
    mine: false,
    revealed: false,
    flagged: false,
    exploded: false,
    adjacent: 0,
  };
}

function cloneGame(game) {
  return {
    ...game,
    tiles: game.tiles.map((tile) => ({ ...tile })),
  };
}

export function createGame(difficultyKey = 'easy', seed = Date.now(), override = {}) {
  const difficulty = DIFFICULTIES[difficultyKey] ?? DIFFICULTIES.easy;
  const width = override.width ?? difficulty.width;
  const height = override.height ?? difficulty.height;
  const mineCount = override.mines ?? difficulty.mines;
  const tiles = Array.from({ length: width * height }, (_, index) => makeTile(index));
  const game = {
    difficulty: difficulty.key,
    width,
    height,
    mineCount,
    tiles,
    generated: false,
    status: 'ready',
    seed,
    flagsPlaced: 0,
    revealedSafeCount: 0,
    startedAt: null,
    completedSeconds: null,
  };

  if (override.minePositions) {
    return placeMines(game, override.minePositions);
  }

  return game;
}

export function indexFor(game, x, y) {
  return y * game.width + x;
}

export function coordsFor(game, index) {
  return {
    x: index % game.width,
    y: Math.floor(index / game.width),
  };
}

export function isInBounds(game, x, y) {
  return x >= 0 && y >= 0 && x < game.width && y < game.height;
}

export function neighbors(game, x, y) {
  const cells = [];
  for (let dy = -1; dy <= 1; dy += 1) {
    for (let dx = -1; dx <= 1; dx += 1) {
      if (dx === 0 && dy === 0) {
        continue;
      }
      const nx = x + dx;
      const ny = y + dy;
      if (isInBounds(game, nx, ny)) {
        cells.push(indexFor(game, nx, ny));
      }
    }
  }
  return cells;
}

function isSafeZone(game, index, safeX, safeY) {
  const { x, y } = coordsFor(game, index);
  return Math.abs(x - safeX) <= 1 && Math.abs(y - safeY) <= 1;
}

function calculateAdjacency(game) {
  game.tiles.forEach((tile, index) => {
    const { x, y } = coordsFor(game, index);
    tile.adjacent = neighbors(game, x, y).filter((neighborIndex) => {
      return game.tiles[neighborIndex].mine;
    }).length;
  });
}

function placeMines(game, minePositions) {
  const next = cloneGame(game);
  next.tiles.forEach((tile) => {
    tile.mine = false;
    tile.revealed = false;
    tile.flagged = false;
    tile.exploded = false;
    tile.adjacent = 0;
  });

  [...new Set(minePositions)].slice(0, next.mineCount).forEach((index) => {
    if (next.tiles[index]) {
      next.tiles[index].mine = true;
    }
  });

  next.mineCount = next.tiles.filter((tile) => tile.mine).length;
  next.generated = true;
  calculateAdjacency(next);
  return next;
}

function generateMines(game, safeX, safeY) {
  const next = cloneGame(game);
  const random = makeRandom(next.seed);
  const safeCandidates = next.tiles
    .map((_, index) => index)
    .filter((index) => !isSafeZone(next, index, safeX, safeY));
  const fallbackCandidates = next.tiles
    .map((_, index) => index)
    .filter((index) => index !== indexFor(next, safeX, safeY));
  const candidates =
    safeCandidates.length >= next.mineCount ? safeCandidates : fallbackCandidates;

  for (let index = candidates.length - 1; index > 0; index -= 1) {
    const swapIndex = Math.floor(random() * (index + 1));
    [candidates[index], candidates[swapIndex]] = [candidates[swapIndex], candidates[index]];
  }

  const minePositions = candidates.slice(0, next.mineCount);
  const flagged = next.tiles
    .map((tile, index) => (tile.flagged ? index : -1))
    .filter((index) => index >= 0);
  const generated = placeMines(next, minePositions);

  flagged.forEach((index) => {
    if (generated.tiles[index] && generated.flagsPlaced < generated.mineCount) {
      generated.tiles[index].flagged = true;
    }
  });
  generated.flagsPlaced = generated.tiles.filter((tile) => tile.flagged).length;
  return generated;
}

function revealAllMines(game, explodedIndex) {
  game.tiles.forEach((tile, index) => {
    if (tile.mine) {
      tile.revealed = true;
      tile.exploded = index === explodedIndex;
    }
  });
}

function revealSafeRegion(game, startIndex) {
  const queue = [startIndex];
  const visited = new Set();

  while (queue.length > 0) {
    const index = queue.shift();
    if (visited.has(index)) {
      continue;
    }
    visited.add(index);

    const tile = game.tiles[index];
    if (!tile || tile.revealed || tile.flagged || tile.mine) {
      continue;
    }

    tile.revealed = true;
    game.revealedSafeCount += 1;

    if (tile.adjacent !== 0) {
      continue;
    }

    const { x, y } = coordsFor(game, index);
    neighbors(game, x, y).forEach((neighborIndex) => {
      const neighbor = game.tiles[neighborIndex];
      if (!neighbor.revealed && !neighbor.flagged && !neighbor.mine) {
        queue.push(neighborIndex);
      }
    });
  }
}

export function toggleFlag(game, x, y) {
  if (!isInBounds(game, x, y) || game.status === 'lost' || game.status === 'won') {
    return game;
  }

  const next = cloneGame(game);
  const index = indexFor(next, x, y);
  const tile = next.tiles[index];
  if (tile.revealed) {
    return game;
  }
  if (!tile.flagged && next.flagsPlaced >= next.mineCount) {
    return game;
  }

  tile.flagged = !tile.flagged;
  next.flagsPlaced += tile.flagged ? 1 : -1;
  return next;
}

export function revealTile(game, x, y) {
  if (!isInBounds(game, x, y) || game.status === 'lost' || game.status === 'won') {
    return game;
  }

  let next = cloneGame(game);
  if (!next.generated) {
    next = generateMines(next, x, y);
  }

  const index = indexFor(next, x, y);
  const tile = next.tiles[index];
  if (tile.flagged || tile.revealed) {
    return game;
  }

  if (next.status === 'ready') {
    next.status = 'playing';
    next.startedAt = next.startedAt ?? Date.now();
  }

  if (tile.mine) {
    tile.revealed = true;
    tile.exploded = true;
    revealAllMines(next, index);
    next.status = 'lost';
    return next;
  }

  revealSafeRegion(next, index);

  const safeTiles = next.width * next.height - next.mineCount;
  if (next.revealedSafeCount >= safeTiles) {
    next.status = 'won';
  }

  return next;
}

export function flagsRemaining(game) {
  return Math.max(0, game.mineCount - game.flagsPlaced);
}

