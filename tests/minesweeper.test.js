import { describe, expect, it } from 'vitest';
import {
  createGame,
  DIFFICULTIES,
  revealTile,
  toggleFlag,
} from '../src/logic/minesweeper.js';

describe('minesweeper logic', () => {
  it('uses the requested difficulty dimensions and mine count', () => {
    const game = createGame('hard', 12);

    expect(game.width).toBe(DIFFICULTIES.hard.width);
    expect(game.height).toBe(DIFFICULTIES.hard.height);
    expect(game.mineCount).toBe(DIFFICULTIES.hard.mines);
    expect(game.tiles).toHaveLength(30 * 16);
  });

  it('keeps the first revealed tile and neighbors mine-free', () => {
    const game = createGame('easy', 123);
    const next = revealTile(game, 4, 4);

    expect(next.status).toBe('playing');
    for (let y = 3; y <= 5; y += 1) {
      for (let x = 3; x <= 5; x += 1) {
        expect(next.tiles[y * next.width + x].mine).toBe(false);
      }
    }
  });

  it('expands empty regions and reveals bordering numbers', () => {
    const game = createGame('easy', 1, {
      width: 4,
      height: 4,
      mines: 1,
      minePositions: [15],
    });

    const next = revealTile(game, 0, 0);

    expect(next.tiles[0].revealed).toBe(true);
    expect(next.tiles[10].revealed).toBe(true);
    expect(next.tiles[15].revealed).toBe(false);
    expect(next.revealedSafeCount).toBeGreaterThan(8);
  });

  it('toggles flags and prevents reveal of flagged tiles', () => {
    const game = createGame('easy', 1, {
      width: 2,
      height: 2,
      mines: 1,
      minePositions: [3],
    });

    const flagged = toggleFlag(game, 0, 0);
    const revealed = revealTile(flagged, 0, 0);
    const unflagged = toggleFlag(flagged, 0, 0);

    expect(flagged.tiles[0].flagged).toBe(true);
    expect(flagged.flagsPlaced).toBe(1);
    expect(revealed.tiles[0].revealed).toBe(false);
    expect(unflagged.tiles[0].flagged).toBe(false);
  });

  it('loses and reveals mines when a mine is clicked', () => {
    const game = createGame('easy', 1, {
      width: 2,
      height: 2,
      mines: 1,
      minePositions: [3],
    });

    const next = revealTile(game, 1, 1);

    expect(next.status).toBe('lost');
    expect(next.tiles[3].exploded).toBe(true);
    expect(next.tiles[3].revealed).toBe(true);
  });

  it('wins when all safe tiles are revealed', () => {
    const game = createGame('easy', 1, {
      width: 2,
      height: 1,
      mines: 1,
      minePositions: [1],
    });

    const next = revealTile(game, 0, 0);

    expect(next.status).toBe('won');
    expect(next.revealedSafeCount).toBe(1);
  });
});

