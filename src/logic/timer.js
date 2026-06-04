export function createTimerState() {
  return {
    elapsed: 0,
    running: false,
    startedAt: null,
  };
}

export function startTimer(timer, now = Date.now()) {
  if (timer.running || timer.startedAt !== null) {
    return timer;
  }

  return {
    elapsed: 0,
    running: true,
    startedAt: now,
  };
}

export function tickTimer(timer, now = Date.now()) {
  if (!timer.running || timer.startedAt === null) {
    return timer;
  }

  return {
    ...timer,
    elapsed: Math.max(0, Math.floor((now - timer.startedAt) / 1000)),
  };
}

export function stopTimer(timer, now = Date.now()) {
  if (!timer.running) {
    return timer;
  }

  return {
    ...tickTimer(timer, now),
    running: false,
  };
}

export function resetTimer() {
  return createTimerState();
}

