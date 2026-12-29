# Circuit Rescue

DAA Review 1 • Two-player circuit puzzle

## First commit — puzzle engine

Run `node --test` with Node.js 20+ in this directory. No dependencies.
To inspect a generated puzzle and its minimum-turn solution, run

```sh
node -e "const C=require('./circuit'); const b=C.puzzle(0); console.table([0,5,10,15,20].map(i=>b.slice(i,i+5))); console.log(C.solve(b))"
```

### Backtracking and branch and bound

Index the 5×5 grid from 0 to 24 in row order. Power enters tile 10 from the west and must leave tile 14 to the east. North, east, south and west use bits 1, 2, 4 and 8. A tile with value 9 connects west and north. One clockwise turn changes it to 3. Zero blocks the path.

1. Start at tile 10 with entry bit 8. Branch over the distinct rotations that accept the incoming wire.
2. Follow the other port. Reject obstacles, edges and visited tiles. With two ports per wire a successful route never needs to revisit a tile.
3. Save the cheapest completed route. Prune a branch when its cost reaches the best known cost because every extra turn has nonnegative cost.
4. Pop the tentative step and unmark the tile on return so a different branch can use it.

Every valid simple route is considered unless its lower bound rules out improvement. Off-route rotations cannot improve connectivity. The cheapest path therefore gives the minimum number of clockwise clicks. For V tiles there are at most two compatible choices per step, giving a loose O(2^V) time bound and O(V) auxiliary space. Live tracing takes O(V) time and space.

Example: five vertical straight tiles across the middle row require five turns. After one correct turn the remaining minimum is four. An insulating middle tile with both adjacent rows blocked makes the cost infinite.

### Voltage constraint

Use `const {board,volts,target} = Circuit.station(0)` and pass all three arguments to `Circuit.solve(board,volts,target)` or `Circuit.trace(board,volts,target)`. Stations 0–2 use signed voltage contributions. A connected 8 V route fails a 5 V target. The solver continues searching until it finds the cheapest valid route. A negative tile can reduce the sum, so pruning on voltage overshoot alone would be incorrect.
