const test = require('node:test');
const assert = require('node:assert/strict');
const C = require('../circuit');

test('clockwise turns preserve geometry', () => {
  assert.equal(C.rotate(9), 3);
  assert.equal(C.rotate(5), 10);
  assert.equal(C.rotate(0), 0);
});

test('known minimum, open circuit and disconnected sink', () => {
  const board = Array(25).fill(0);
  board.fill(5,10,15);
  assert.equal(C.solve(board).cost,5);
  board.fill(10,10,15);
  assert.ok(C.trace(board).done);
  assert.equal(C.solve(board).cost,0);
  board[12] = 0;
  assert.equal(C.solve(board).cost,Infinity);
  assert.equal(C.trace(board).powered.size,2);
  assert.equal(C.trace(board).done,false);
});

test('choose cheaper of two paths', () => {
  const board = Array(25).fill(0);
  board.splice(5,15,0,6,10,12,0, 10,12,0,6,10, 0,3,10,9,0);
  assert.equal(C.solve(board).cost,0);
  board[16] = 12;
  assert.equal(C.solve(board).cost,2);
});

test('300 reproducible puzzles can be completed at the reported cost', () => {
  let seed = 42;
  const random = () => (seed = seed * 16807 % 2147483647) / 2147483647;
  for (let k=0; k<300; k++) {
    const board = C.puzzle(k%3,random);
    const {cost,path} = C.solve(board);
    assert.ok(cost > 0 && Number.isFinite(cost));
    assert.equal(C.trace(board).done,false);
    assert.equal(path.reduce((sum,s) => sum+s.turns,0),cost);
    for (const {index,turns} of path)
      for (let t=0;t<turns;t++) board[index] = C.rotate(board[index]);
    assert.ok(C.trace(board).done);
  }
});

test('efficiency first, then time, then draw', () => {
  const a = {moves:8,ms:27000};
  assert.ok(C.compare(a,{moves:9,ms:9000}) < 0);
  assert.ok(C.compare(a,{moves:8,ms:26000}) > 0);
  assert.equal(C.compare(a,a),0);
});

test('a connected but overvoltage route forces backtracking', () => {
  const board = Array(25).fill(0);
  board.splice(5,15,0,6,10,12,0, 10,12,0,6,10, 0,3,10,9,0);
  const volts = {7:5,17:8};
  const live = C.trace(board,volts,5);
  assert.ok(live.connected && !live.done);
  assert.equal(live.voltage,8);
  assert.equal(C.solve(board,volts,5).cost,4);
  assert.equal(C.solve(board,volts,9).cost,Infinity);
});

test('every station has a reachable voltage', () => {
  for (let i=0;i<300;i++) {
    const {board,volts,target} = C.station(i%3);
    const {path,cost} = C.solve(board,volts,target);
    assert.ok(Number.isFinite(cost) && cost > 0);
    for (const {index,turns} of path)
      for (let t=0;t<turns;t++) board[index] = C.rotate(board[index]);
    assert.ok(C.trace(board,volts,target).done);
  }
});
