import { useEffect, useRef, useState } from 'react';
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
  const [openPanel, setOpenPanel] = useState(null);
  const barRef = useRef(null);

  useEffect(() => {
    function handlePointerDown(event) {
      if (barRef.current && !barRef.current.contains(event.target)) {
        setOpenPanel(null);
      }
    }

    function handleKeyDown(event) {
      if (event.key === 'Escape') {
        setOpenPanel(null);
      }
    }

    document.addEventListener('pointerdown', handlePointerDown);
    document.addEventListener('keydown', handleKeyDown);
    return () => {
      document.removeEventListener('pointerdown', handlePointerDown);
      document.removeEventListener('keydown', handleKeyDown);
    };
  }, []);

  function togglePanel(panel) {
    setOpenPanel((current) => (current === panel ? null : panel));
  }

  return (
    <header className="top-bar" ref={barRef}>
      <span className="panel-bolt bolt-a" aria-hidden="true" />
      <span className="panel-bolt bolt-b" aria-hidden="true" />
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

      <div className="stat-tile warning-meter">
        <span>Mines left</span>
        <strong>{flagsRemaining}</strong>
      </div>

      <ControlsPanel
        open={openPanel === 'controls'}
        onToggle={() => togglePanel('controls')}
      />
      <LeaderboardPanel
        open={openPanel === 'leaderboard'}
        scores={scores}
        onToggle={() => togglePanel('leaderboard')}
        onClearScores={onClearScores}
      />

      <button className="pixel-button new-game-button" type="button" onClick={onNewGame}>
        New Game
      </button>
    </header>
  );
}
