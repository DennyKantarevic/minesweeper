import { useEffect, useMemo, useRef, useState } from 'react';

const START_TRANSITION_MS = 2550;

export default function StartScreen({ onStart }) {
  const [detonating, setDetonating] = useState(false);
  const transitionTimeoutRef = useRef(null);
  const boxes = useMemo(() => {
    return Array.from({ length: 45 }, (_, index) => {
      const row = Math.floor(index / 9);
      const col = index % 9;
      return {
        id: index,
        delay: `${(Math.abs(col - 4) + Math.abs(row - 2)) * 45}ms`,
        dx: `${(col - 4) * 18}px`,
        dy: `${(row - 2) * 16 - 90}px`,
      };
    });
  }, []);

  useEffect(() => {
    return () => {
      window.clearTimeout(transitionTimeoutRef.current);
    };
  }, []);

  function handleStart() {
    if (detonating) {
      return;
    }
    setDetonating(true);
    transitionTimeoutRef.current = window.setTimeout(() => {
      transitionTimeoutRef.current = null;
      onStart();
    }, START_TRANSITION_MS);
  }

  return (
    <section className={`start-screen ${detonating ? 'is-detonating' : ''}`}>
      <div className="start-copy">
        <div className="title-sign">
          <span className="title-rivet title-rivet-left" aria-hidden="true" />
          <span className="title-rivet title-rivet-right" aria-hidden="true" />
          <p className="eyebrow">Bomb Squad Puzzle Cabinet</p>
          <h1>
            <span>Mine</span>
            <span>Sweeper</span>
          </h1>
          <p className="title-ticket">Web detonation lab</p>
        </div>
        <p className="start-instruction">Click the live bomb to arm the board.</p>
      </div>

      <div className="start-grid start-board" aria-hidden="true">
        <span className="board-nail top-left" />
        <span className="caution-tape tape-one top-left" />
        <span className="caution-tape tape-two bottom-right" />
        {boxes.map((box) => (
          <span
            key={box.id}
            className="start-box"
            style={{
              '--delay': box.delay,
              '--dx': box.dx,
              '--dy': box.dy,
            }}
          />
        ))}
        <button
          className="start-bomb"
          type="button"
          onClick={handleStart}
          disabled={detonating}
          aria-label="Start game"
        >
          <span className="bomb-sprite large" />
        </button>
      </div>
    </section>
  );
}
