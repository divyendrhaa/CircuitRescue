// Port bits, clockwise from north. 3 = north + east, 5 = north + south.
const Circuit = (() => {
  const N = 5, start = 10, end = 14;
  function station(level, random = Math.random) {
    const board = puzzle(level, random);
    const volts = [
      {6:3, 7:2, 16:4, 17:3},
      {1:4, 8:-2, 21:6, 23:-1},
      {2:4, 8:3, 16:6, 17:-2, 22:2}
    ][level];
    const target = level < 2 ? 5 :
      solve(board).path.reduce((sum, step) => sum + (volts[step.index] || 0), 0);
    return {board, volts, target};
  }
  const directions = [1, 2, 4, 8];
  const delta = [-N, 1, N, -1];
  function rotate(mask) {
    return ((mask << 1) & 15) | (mask >> 3);
  }

  // A wire has two ports. Once the entry is fixed, each possible exit
  // defines a branch. Never visit the same tile twice on a path.
  function solve(board, volts = {}, target = 0) {
    let cost = Infinity, path = [], branches = 0, pruned = 0;
    const stack = [], seen = new Set();
    function visit(index, entry, spent, voltage = 0) {
      if (!board[index] || seen.has(index)) return;
      seen.add(index);
      voltage += volts[index] || 0;
      let mask = board[index];
      const period = mask === 5 || mask === 10 ? 2 : 4;
      for (let turns = 0; turns < period; turns++, mask = rotate(mask)) {
        if (!(mask & entry)) continue;
        branches++;
        const nextCost = spent + turns;
        if (nextCost >= cost) {
          pruned++;
          continue;
        }
        const exit = mask ^ entry;
        const d = directions.indexOf(exit);
        stack.push({index, turns});
        if (index === end && exit === 2) {
          if (voltage === target) path = stack.slice();
          if (voltage === target) cost = nextCost;
        } else if (!(exit === 8 && index % N === 0) &&
                   !(exit === 2 && index % N === N - 1)) {
          visit(index + delta[d], directions[(d + 2) % 4], nextCost, voltage);
        }
        stack.pop();
      }
      seen.delete(index);
    }
    visit(start, 8, 0);
    return {cost, path, branches, pruned};
  }

  function trace(board, volts = {}, target = 0) {
    let voltage = 0;
    const powered = new Set();
    let i = start, entry = 8;
    while ((board[i] & entry) && !powered.has(i)) {
      powered.add(i);
      voltage += volts[i] || 0;
      const exit = board[i] ^ entry;
      if (i === end && exit === 2) return {powered, voltage, connected:true, done: voltage === target};
      if ((exit === 8 && i % N === 0) || (exit === 2 && i % N === N - 1)) break;
      const d = directions.indexOf(exit);
      i += delta[d];
      entry = directions[(d + 2) % 4];
    }
    return {powered, voltage, connected:false, done:false};
  }

  // Each template contains a guaranteed route. Zeroes are insulators.
  const layouts = [
    [0,3,5,3,0, 3,3,5,3,3, 5,3,0,3,5, 3,3,5,3,3, 0,5,3,5,0],
    [3,5,3,3,0, 5,0,3,5,3, 3,3,0,3,3, 5,3,5,3,5, 3,5,5,5,3],
    [0,3,5,5,3, 3,3,0,3,3, 3,0,3,3,3, 3,5,3,0,5, 0,3,5,5,3]
  ];
  function puzzle(level, random = Math.random) {
    const board = layouts[level].map(mask => {
      let n = Math.floor(random() * 4);
      while (n-- > 0) mask = rotate(mask);
      return mask;
    });
    // Make trivial scrambles harder without an unbounded retry loop.
    if (solve(board).cost < 4) {
      board[start] = level ? 3 : 5;
      board[end] = level ? 12 : 5;
    }
    return board;
  }
  function compare(a,b) {
    return a.moves - b.moves || a.ms - b.ms;
  }
  return {rotate, solve, trace, puzzle, station, compare};
})();
if (typeof module !== 'undefined') module.exports = Circuit;
