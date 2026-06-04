import { useEffect, useMemo, useRef, useState } from 'react';
import Board from './components/Board.jsx';
import GameOverModal from './components/GameOverModal.jsx';
import StartScreen from './components/StartScreen.jsx';
import TopBar from './components/TopBar.jsx';
import { addScore, clearScores, readScores } from './logic/leaderboard.js';
import { createGame, DIFFICULTIES, revealTile, toggleFlag } from './logic/minesweeper.js';
import {
  createTimerState,
  resetTimer,
  startTimer,
  stopTimer,
  tickTimer,
} from './logic/timer.js';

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
  const [timer, setTimer] = useState(() => createTimerState());
  const [scores, setScores] = useState(() => readScores());
  const [blastCell, setBlastCell] = useState(null);
  const [lastResult, setLastResult] = useState(null);
  const scoreSavedRef = useRef(false);
  const finalizingRef = useRef(false);

  useEffect(() => {
    if (scene !== 'playing' || !timer.running) {
      return undefined;
    }

    const id = window.setInterval(() => {
      setTimer((current) => tickTimer(current));
    }, 1000);

    return () => window.clearInterval(id);
  }, [scene, timer.running]);

  useEffect(() => {
    if (game.status === 'won' && !scoreSavedRef.current) {
      const stopped = stopTimer(timer);
      const seconds = Math.max(1, stopped.elapsed);
      setTimer(stopped);
      setScores(addScore(game.difficulty, seconds));
      scoreSavedRef.current = true;
      finalizingRef.current = true;
      setLastResult({ type: 'won', seconds });
    }

    if (game.status === 'lost' && !lastResult) {
      const stopped = stopTimer(timer);
      const seconds = stopped.elapsed;
      setTimer(stopped);
      finalizingRef.current = true;
      setLastResult({ type: 'lost', seconds });
    }
  }, [game, lastResult, timer]);

  const boardClass = useMemo(() => {
    return `board-frame difficulty-${difficulty}`;
  }, [difficulty]);

  function startGame(nextDifficulty = difficulty) {
    const nextGame = createGame(nextDifficulty, makeSeed());
    setDifficulty(nextDifficulty);
    setGame(nextGame);
    setTimer(resetTimer());
    setBlastCell(null);
    setLastResult(null);
    scoreSavedRef.current = false;
    finalizingRef.current = false;
    setScene('playing');
  }

  function changeDifficulty(nextDifficulty) {
    startGame(nextDifficulty);
  }

  function handleReveal(x, y) {
    setGame((current) => {
      const next = revealTile(current, x, y);
      if (next !== current && current.status === 'ready') {
        setTimer((currentTimer) => startTimer(currentTimer));
      }
      if (next !== current && (next.status === 'lost' || next.status === 'won') && !finalizingRef.current) {
        setTimer((currentTimer) => stopTimer(currentTimer));
      }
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
            elapsed={formatTime(timer.elapsed)}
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
