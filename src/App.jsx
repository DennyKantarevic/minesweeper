import { useEffect, useMemo, useRef, useState } from 'react';
import Board from './components/Board.jsx';
import GameOverModal from './components/GameOverModal.jsx';
import StartScreen from './components/StartScreen.jsx';
import TopBar from './components/TopBar.jsx';
import { addScore, clearScores, readScores } from './logic/leaderboard.js';
import { createGame, DIFFICULTIES, revealTile, toggleFlag } from './logic/minesweeper.js';

function formatTime(seconds) {
  const minutes = Math.floor(seconds / 60);
  const remaining = seconds % 60;
  return `${String(minutes).padStart(2, '0')}:${String(remaining).padStart(2, '0')}`;
}

function makeSeed() {
  return Math.floor(Math.random() * 2_000_000_000);
}

export default function App() {
  const [scene, setScene] = useState('start');
  const [difficulty, setDifficulty] = useState('easy');
  const [game, setGame] = useState(() => createGame('easy', makeSeed()));
  const [elapsed, setElapsed] = useState(0);
  const [scores, setScores] = useState(() => readScores());
  const [blastCell, setBlastCell] = useState(null);
  const [lastResult, setLastResult] = useState(null);
  const scoreSavedRef = useRef(false);

  const config = DIFFICULTIES[difficulty];

  useEffect(() => {
    if (scene !== 'playing' || game.status !== 'playing' || !game.startedAt) {
      return undefined;
    }

    const id = window.setInterval(() => {
      setElapsed(Math.floor((Date.now() - game.startedAt) / 1000));
    }, 300);

    return () => window.clearInterval(id);
  }, [game.startedAt, game.status, scene]);

  useEffect(() => {
    if (game.status === 'won' && !scoreSavedRef.current) {
      const seconds = Math.max(1, Math.floor((Date.now() - game.startedAt) / 1000));
      setElapsed(seconds);
      setScores(addScore(game.difficulty, seconds));
      scoreSavedRef.current = true;
      setLastResult({ type: 'won', seconds });
    }

    if (game.status === 'lost' && !lastResult) {
      const seconds = game.startedAt ? Math.floor((Date.now() - game.startedAt) / 1000) : elapsed;
      setLastResult({ type: 'lost', seconds });
    }
  }, [elapsed, game, lastResult]);

  const boardClass = useMemo(() => {
    return `board-frame difficulty-${difficulty}`;
  }, [difficulty]);

  function startGame(nextDifficulty = difficulty) {
    const nextGame = createGame(nextDifficulty, makeSeed());
    setDifficulty(nextDifficulty);
    setGame(nextGame);
    setElapsed(0);
    setBlastCell(null);
    setLastResult(null);
    scoreSavedRef.current = false;
    setScene('playing');
  }

  function changeDifficulty(nextDifficulty) {
    startGame(nextDifficulty);
  }

  function handleReveal(x, y) {
    setGame((current) => {
      const next = revealTile(current, x, y);
      if (next !== current && next.status === 'lost') {
        setBlastCell({ x, y, id: `${x}-${y}-${Date.now()}` });
      }
      return next;
    });
  }

  function handleFlag(x, y) {
    setGame((current) => toggleFlag(current, x, y));
  }

  function handleClearScores() {
    clearScores();
    setScores(readScores());
  }

  return (
    <main className="app-shell">
      {scene === 'start' ? (
        <StartScreen onStart={() => startGame(difficulty)} />
      ) : (
        <section className="game-shell" aria-label="Minesweeper game">
          <TopBar
            difficulty={difficulty}
            difficulties={DIFFICULTIES}
            elapsed={formatTime(elapsed)}
            flagsRemaining={Math.max(0, game.mineCount - game.flagsPlaced)}
            onDifficultyChange={changeDifficulty}
            onNewGame={() => startGame(difficulty)}
            scores={scores}
            onClearScores={handleClearScores}
          />

          <div className={boardClass}>
            <Board
              game={game}
              blastCell={blastCell}
              onReveal={handleReveal}
              onFlag={handleFlag}
            />
          </div>

          <GameOverModal
            result={lastResult}
            difficulty={difficulty}
            difficulties={DIFFICULTIES}
            visible={game.status === 'won' || game.status === 'lost'}
            onRetry={() => startGame(difficulty)}
            onDifficultyChange={changeDifficulty}
          />
        </section>
      )}
    </main>
  );
}

