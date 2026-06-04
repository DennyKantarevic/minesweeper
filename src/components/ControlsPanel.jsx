export default function ControlsPanel() {
  return (
    <details className="dropdown">
      <summary>Controls</summary>
      <div className="dropdown-panel controls-panel">
        <p>
          <strong>Windows:</strong> Left click = reveal, Shift + click = flag.
        </p>
        <p>
          <strong>macOS:</strong> Left click = reveal, Shift + click = flag.
        </p>
        <p>
          <strong>Optional:</strong> Right click = flag.
        </p>
      </div>
    </details>
  );
}

