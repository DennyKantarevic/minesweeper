function formatTime(seconds) {
  const minutes = Math.floor(seconds / 60);
  const remaining = seconds % 60;
  return `${String(minutes).padStart(2, '0')}:${String(remaining).padStart(2, '0')}`;
}

const LABELS = {
  easy: 'Easy',
  medium: 'Medium',
  hard: 'Hard',
};

export default function LeaderboardPanel({ open, scores, onToggle, onClearScores }) {
  return (
    <div className={`dropdown leaderboard-dropdown pull-tab ${open ? 'is-open' : ''}`}>
      <button
        className="tab-button"
        type="button"
        aria-expanded={open}
        onClick={onToggle}
      >
        Leaderboard
      </button>
      {open && (
        <div className="dropdown-panel leaderboard-panel">
          <h3 className="log-title">Maintenance Log</h3>
          {Object.entries(LABELS).map(([key, label]) => (
            <section key={key} className="score-column">
              <h3>{label}</h3>
              {scores[key]?.length ? (
                <ol>
                  {scores[key].map((score) => (
                    <li key={`${score.seconds}-${score.playedAt}`}>
                      <span>{formatTime(score.seconds)}</span>
                    </li>
                  ))}
                </ol>
              ) : (
                <p className="empty-score">No clears yet</p>
              )}
            </section>
          ))}
          <button className="clear-button" type="button" onClick={onClearScores}>
            Reset leaderboard
          </button>
        </div>
      )}
    </div>
  );
}
