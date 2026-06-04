function tileLabel(tile) {
  if (tile.flagged && !tile.revealed) {
    return 'Flagged tile';
  }
  if (!tile.revealed) {
    return 'Hidden tile';
  }
  if (tile.mine) {
    return tile.exploded ? 'Exploded mine' : 'Mine';
  }
  if (tile.adjacent > 0) {
    return `${tile.adjacent} adjacent mines`;
  }
  return 'Empty tile';
}

export default function Tile({ tile, x, y, blast, disabled, onReveal, onFlag }) {
  const classes = [
    'tile',
    tile.revealed ? 'is-revealed' : 'is-hidden',
    tile.flagged && !tile.revealed ? 'is-flagged' : '',
    tile.mine && tile.revealed ? 'is-mine' : '',
    tile.exploded ? 'is-exploded' : '',
    tile.adjacent > 0 && tile.revealed && !tile.mine ? `number-${tile.adjacent}` : '',
    blast ? 'blast-origin' : '',
  ]
    .filter(Boolean)
    .join(' ');

  function handleClick(event) {
    if (disabled) {
      return;
    }
    if (event.shiftKey) {
      onFlag(x, y);
      return;
    }
    onReveal(x, y);
  }

  function handleContextMenu(event) {
    event.preventDefault();
    if (!disabled) {
      onFlag(x, y);
    }
  }

  return (
    <button
      type="button"
      className={classes}
      aria-label={tileLabel(tile)}
      onClick={handleClick}
      onContextMenu={handleContextMenu}
    >
      {tile.flagged && !tile.revealed && <span className="flag-sprite" aria-hidden="true" />}
      {tile.revealed && tile.mine && <span className="bomb-sprite" aria-hidden="true" />}
      {tile.revealed && !tile.mine && tile.adjacent > 0 && (
        <span className="tile-number">{tile.adjacent}</span>
      )}
    </button>
  );
}

