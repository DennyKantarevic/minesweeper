const STORAGE_KEY = 'minesweeper-web-leaderboard';
const DIFFICULTIES = ['easy', 'medium', 'hard'];

function emptyScores() {
  return { easy: [], medium: [], hard: [] };
}

export function readScores() {
  try {
    const parsed = JSON.parse(localStorage.getItem(STORAGE_KEY) ?? 'null');
    const scores = emptyScores();
    DIFFICULTIES.forEach((difficulty) => {
      if (Array.isArray(parsed?.[difficulty])) {
        scores[difficulty] = parsed[difficulty]
          .filter((entry) => Number.isFinite(entry.seconds))
          .map((entry) => ({
            seconds: entry.seconds,
            playedAt: entry.playedAt ?? new Date().toISOString(),
          }))
          .sort((left, right) => left.seconds - right.seconds)
          .slice(0, 5);
      }
    });
    return scores;
  } catch {
    return emptyScores();
  }
}

function writeScores(scores) {
  localStorage.setItem(STORAGE_KEY, JSON.stringify(scores));
}

export function getBestScores(difficulty) {
  return readScores()[difficulty] ?? [];
}

export function addScore(difficulty, seconds) {
  if (!DIFFICULTIES.includes(difficulty) || !Number.isFinite(seconds)) {
    return readScores();
  }

  const scores = readScores();
  scores[difficulty] = [
    ...scores[difficulty],
    { seconds, playedAt: new Date().toISOString() },
  ]
    .sort((left, right) => left.seconds - right.seconds)
    .slice(0, 5);
  writeScores(scores);
  return scores;
}

export function clearScores() {
  writeScores(emptyScores());
}

