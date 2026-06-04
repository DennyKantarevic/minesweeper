import { useMemo, useState } from 'react';

export default function StartScreen({ onStart }) {
  const [detonating, setDetonating] = useState(false);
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

  function handleStart() {
    if (detonating) {
      return;
    }
    setDetonating(true);
    window.setTimeout(onStart, 1050);
  }

  return (
    <section className={`start-screen ${detonating ? 'is-detonating' : ''}`}>
      <div className="start-copy">
        <p className="eyebrow">Pixel clearance crew</p>
        <h1>Minesweeper Web</h1>
        <p>Click the bomb to blast into the board.</p>
      </div>

      <div className="start-grid" aria-hidden="true">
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
        <button className="start-bomb" type="button" onClick={handleStart} aria-label="Start game">
          <span className="bomb-sprite large" />
        </button>
      </div>
    </section>
  );
}

