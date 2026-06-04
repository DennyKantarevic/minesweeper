# Minesweeper Web

A polished arcade-style Minesweeper website built with React and Vite. The game runs in the browser on localhost and includes animated start/game-over flows, difficulty settings, timer, controls help, localStorage leaderboards, and custom CSS sprite-style tiles.

## Features

- Fully playable Minesweeper with first-click-safe mine placement.
- Recursive reveal for empty spaces and border numbers.
- Win/loss detection with mine reveal on loss.
- Flagging with Shift + click and right click.
- Easy, Medium, and Hard difficulty settings.
- Animated start screen with a clickable bomb and scattering tiles.
- Explosion effect on mine click.
- Timer and flags remaining counter.
- Controls dropdown and leaderboard dropdown.
- LocalStorage leaderboard with top 5 times per difficulty.
- Clear/reset leaderboard button.
- Responsive arcade/pixel-inspired design.

## Controls

- Windows: Left click = reveal, Shift + click = flag.
- macOS: Left click = reveal, Shift + click = flag.
- Optional: Right click = flag.

The board prevents the browser context menu so right click can be used for flagging.

## Difficulties

| Difficulty | Board | Mines |
| --- | ---: | ---: |
| Easy | 9 x 9 | 10 |
| Medium | 16 x 16 | 40 |
| Hard | 30 x 16 | 99 |

## Run Locally

Install dependencies:

```bash
npm install
```

Start the Vite dev server:

```bash
npm run dev
```

Then open the localhost URL printed by Vite, typically:

```text
http://127.0.0.1:5173/
```

## Scripts

```bash
npm run dev      # Start local Vite dev server
npm test         # Run Vitest logic tests
npm run build    # Build production assets into dist/
npm run preview  # Preview the production build locally
```

## Tech Stack

- React
- Vite
- JavaScript
- CSS animations and CSS sprite-style art
- Vitest
- localStorage

## GitHub Setup Notes

Recommended repository name:

```text
minesweeper-web
```

If GitHub CLI is authenticated:

```bash
gh repo create minesweeper-web --public --source=. --remote=origin --push
```

Manual push alternative:

```bash
git remote add origin https://github.com/YOUR_USERNAME/minesweeper-web.git
git branch -M main
git push -u origin main
```

## Local Data

Leaderboard entries are stored in browser `localStorage` under this app's origin. Use the in-game Reset leaderboard button to clear saved times.
