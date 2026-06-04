import Tile from './Tile.jsx';

export default function Board({ game, blastCell, onReveal, onFlag }) {
  function handleContextMenu(event) {
    event.preventDefault();
  }

  return (
    <div
      className="board-grid"
      style={{
        '--columns': game.width,
        '--rows': game.height,
      }}
      onContextMenu={handleContextMenu}
      role="grid"
      aria-label={`${game.difficulty} minesweeper board`}
    >
      {game.tiles.map((tile, index) => {
        const x = index % game.width;
        const y = Math.floor(index / game.width);
        return (
          <Tile
            key={tile.id}
            tile={tile}
            x={x}
            y={y}
            blast={blastCell?.x === x && blastCell?.y === y ? blastCell.id : null}
            disabled={game.status === 'won' || game.status === 'lost'}
            onReveal={onReveal}
            onFlag={onFlag}
          />
        );
      })}
    </div>
  );
}

