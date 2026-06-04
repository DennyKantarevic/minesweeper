import { beforeEach, describe, expect, it } from 'vitest';
import {
  addScore,
  clearScores,
  getBestScores,
  readScores,
} from '../src/logic/leaderboard.js';

describe('leaderboard storage', () => {
  beforeEach(() => {
    localStorage.clear();
  });

  it('stores best times by difficulty in ascending order', () => {
    addScore('easy', 42);
    addScore('easy', 18);
    addScore('medium', 77);

    expect(getBestScores('easy')).toEqual([
      expect.objectContaining({ seconds: 18 }),
      expect.objectContaining({ seconds: 42 }),
    ]);
    expect(getBestScores('medium')).toEqual([
      expect.objectContaining({ seconds: 77 }),
    ]);
  });

  it('keeps only the top five scores per difficulty', () => {
    [90, 20, 50, 10, 70, 30].forEach((seconds) => addScore('hard', seconds));

    expect(getBestScores('hard').map((score) => score.seconds)).toEqual([
      10, 20, 30, 50, 70,
    ]);
  });

  it('clears stored scores', () => {
    addScore('easy', 25);
    clearScores();

    expect(readScores()).toEqual({ easy: [], medium: [], hard: [] });
  });
});

