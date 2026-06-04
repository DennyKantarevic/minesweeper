import ControlsPanel from './ControlsPanel.jsx';
import LeaderboardPanel from './LeaderboardPanel.jsx';

export default function TopBar({
  difficulty,
  difficulties,
  elapsed,
  flagsRemaining,
  onDifficultyChange,
  onNewGame,
  scores,
  onClearScores,
}) {
  return (
    <header className="top-bar">
      <label className="control-group difficulty-select">
        <span>Difficulty</span>
        <select value={difficulty} onChange={(event) => onDifficultyChange(event.target.value)}>
          {Object.values(difficulties).map((item) => (
            <option key={item.key} value={item.key}>
              {item.label}
            </option>
          ))}
        </select>
      </label>

      <div className="stat-tile">
        <span>Timer</span>
        <strong>{elapsed}</strong>
      </div>

      <div className="stat-tile">
        <span>Flags</span>
        <strong>{flagsRemaining}</strong>
      </div>

      <ControlsPanel />
      <LeaderboardPanel scores={scores} onClearScores={onClearScores} />

      <button className="pixel-button new-game-button" type="button" onClick={onNewGame}>
        New Game
      </button>
    </header>
  );
}

