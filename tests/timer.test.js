import { describe, expect, it } from 'vitest';
import {
  createTimerState,
  resetTimer,
  startTimer,
  stopTimer,
  tickTimer,
} from '../src/logic/timer.js';

describe('timer logic', () => {
  it('starts from zero and only advances after start', () => {
    const timer = createTimerState();
    const beforeStart = tickTimer(timer, 5_000);
    const started = startTimer(beforeStart, 1_000);
    const ticked = tickTimer(started, 2_250);

    expect(beforeStart.elapsed).toBe(0);
    expect(beforeStart.running).toBe(false);
    expect(started.elapsed).toBe(0);
    expect(started.running).toBe(true);
    expect(ticked.elapsed).toBe(1);
  });

  it('does not restart when start is called repeatedly', () => {
    const started = startTimer(createTimerState(), 1_000);
    const startedAgain = startTimer(started, 9_000);
    const ticked = tickTimer(startedAgain, 10_000);

    expect(startedAgain.startedAt).toBe(1_000);
    expect(ticked.elapsed).toBe(9);
  });

  it('stops and resets cleanly', () => {
    const running = tickTimer(startTimer(createTimerState(), 1_000), 4_100);
    const stopped = stopTimer(running, 4_100);
    const afterStopTick = tickTimer(stopped, 12_000);
    const reset = resetTimer(afterStopTick);

    expect(stopped.elapsed).toBe(3);
    expect(afterStopTick.elapsed).toBe(3);
    expect(afterStopTick.running).toBe(false);
    expect(reset).toEqual(createTimerState());
  });
});
