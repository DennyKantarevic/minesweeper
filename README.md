# Minesweeper

A polished browser-based Minesweeper game with custom visual styling, an animated bomb loading transition, difficulty settings, timer, local leaderboard, and responsive gameplay.

## Live Demo

https://minesweeper-eight-zeta.vercel.app

## Features

- Fully playable Minesweeper
- First-click safe board generation
- Easy, Medium, and Hard difficulties
- Shift + click flagging
- Optional right-click flagging
- Timer
- Local leaderboard
- Controls dropdown
- Animated bomb loading screen
- Smooth game-over and retry flow

## Controls

- Left click: reveal tile
- Shift + left click: flag tile
- Right click: flag tile

## Difficulty Settings

| Difficulty | Board | Mines |
| --- | ---: | ---: |
| Easy | 9 x 9 | 10 |
| Medium | 16 x 16 | 40 |
| Hard | 30 x 16 | 99 |

## Tech Stack

- React
- Vite
- JavaScript
- CSS
- localStorage
- Vercel

## Local Setup

```bash
npm install
npm run dev
```

Open the local URL printed by Vite, usually:

```text
http://127.0.0.1:5173/
```

## Build

```bash
npm run build
```

Preview the production build locally:

```bash
npm run preview
```

## Deployment

This project is set up for Vercel.

- Build command: `npm run build`
- Output directory: `dist`
- Framework: Vite / React

Deploy from the project root:

```bash
npx vercel --prod
```

## Screenshots

Screenshots can be added here:

- Start screen
- Gameplay
- Win / game-over modal

## GitHub Setup

Recommended repository name:

```text
minesweeper
```

If GitHub CLI is authenticated:

```bash
gh repo create minesweeper --public --source . --remote origin --push
```

Manual push alternative:

```bash
git remote add origin https://github.com/YOUR_USERNAME/minesweeper.git
git branch -M main
git push -u origin main
```

## Local Data

Leaderboard entries are stored in browser `localStorage` for the current origin. Use the in-game reset button to clear saved times.
