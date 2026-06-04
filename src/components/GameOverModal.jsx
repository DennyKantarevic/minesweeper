export default function GameOverModal({
  result,
  difficulty,
  difficulties,
  visible,
  onRetry,
  onDifficultyChange,
}) {
  if (!visible || !result) {
    return null;
  }

  const won = result.type === 'won';
  return (
    <div className="modal-backdrop" role="presentation">
      <section className={`game-modal ${won ? 'win-modal' : 'loss-modal'}`} role="dialog">
        <p className="modal-kicker">{won ? 'Sweep complete' : 'Detonation logged'}</p>
        <h2>{won ? 'YOU WIN' : 'GAME OVER'}</h2>
        <p className="modal-time">Time: {String(Math.floor(result.seconds / 60)).padStart(2, '0')}:
          {String(result.seconds % 60).padStart(2, '0')}
        </p>

        <div className="modal-actions">
          <button className="pixel-button" type="button" onClick={onRetry}>
            Retry
          </button>
          <label className="modal-difficulty">
            <span>Change difficulty</span>
            <select value={difficulty} onChange={(event) => onDifficultyChange(event.target.value)}>
              {Object.values(difficulties).map((item) => (
                <option key={item.key} value={item.key}>
                  {item.label}
                </option>
              ))}
            </select>
          </label>
        </div>
      </section>
    </div>
  );
}

