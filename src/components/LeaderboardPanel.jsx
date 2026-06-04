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

export default function LeaderboardPanel({ scores, onClearScores }) {
  return (
    <details className="dropdown leaderboard-dropdown">
      <summary>Leaderboard</summary>
      <div className="dropdown-panel leaderboard-panel">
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
    </details>
  );
}

