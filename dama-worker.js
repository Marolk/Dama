/* Transport only: all move generation and search execute in C++/WASM. */
let enginePromise;
function engine() {
  if (!enginePromise) enginePromise = (async () => {
    importScripts('engine.js');
    return createDamaEngine({locateFile: name => new URL(name, self.location.href).href});
  })();
  return enginePromise;
}
self.onmessage = async ({data}) => {
  try {
    const module = await engine();
    const {id, board, player, history = [], difficulty = 5, timeMs = 0, op = 0} = data;
    if (![8,10].includes(board?.length) || board.some(row => row.length !== board.length)) throw Error('Invalid board dimensions');
    const budgets = [0,0,0,600,1400,2600,2800,2800,10000], depths = [0,0,0,7,14,30,64,64,64];
    const level = [3,4,5,6,7,8].includes(difficulty) ? difficulty : ([1,2].includes(difficulty) ? 8 : 5);
    const budget = [500,1000,2000,3000,6000,10000,15000,20000].includes(timeMs) ? timeMs : budgets[level];
    const input = [1,op,board.length,player,budget,depths[level],...board.flat(),history.length,...history,level>=6?level:0].join(' ');
    const result = JSON.parse(module.ccall('dama_request','string',['string'],[input]));
    if(result.error) throw Error(result.error);
    self.postMessage({id,result});
  } catch(error) { self.postMessage({id:data.id,error:String(error.message || error)}); }
};
