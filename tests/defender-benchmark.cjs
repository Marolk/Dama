const fs = require('node:fs');
const {performance} = require('node:perf_hooks');
const create = require('../dist/engine.js');
(async () => {
  const wasm = await create({wasmBinary: fs.readFileSync('dist/engine.wasm')});
  const board = Array.from({length: 100}, (_, i) => {
    const r = Math.floor(i / 10), c = i % 10;
    return (r + c) % 2 ? (r < 3 ? -1 : r > 6 ? 1 : 0) : 0;
  });
  const measures = [];
  for (const ms of [3000, 6000, 10000, 15000, 20000]) {
    const input = [1, 1, 10, 1, ms, 64, ...board, 0, 8].join(' ');
    const start = performance.now();
    const r = JSON.parse(wasm.ccall('dama_request', 'string', ['string'], [input]));
    if (r.error || !r.best || r.strategy !== 8 || r.elapsedMs > ms + 1000)
      throw Error('Invalid Defender result at ' + ms + 'ms');
    const data = {ms, elapsedMs: Math.round(performance.now()-start), depth: r.depth, nodes: r.nodes, score: r.score, move: [r.best.fromRow, r.best.fromCol, r.best.toRow, r.best.toCol]};
    console.log(JSON.stringify(data)); measures.push(data);
  }
  fs.writeFileSync('build/defender-benchmark.json', JSON.stringify(measures, null, 2));
})();
