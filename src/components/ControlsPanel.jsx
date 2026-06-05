export default function ControlsPanel({ open, onToggle }) {
  return (
    <div className={`dropdown pull-tab ${open ? 'is-open' : ''}`}>
      <button
        className="tab-button"
        type="button"
        aria-expanded={open}
        onClick={onToggle}
      >
        Controls
      </button>
      {open && (
        <div className="dropdown-panel controls-panel">
          <span className="paperclip" aria-hidden="true" />
          <h3>Field Manual</h3>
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
      )}
    </div>
  );
}
