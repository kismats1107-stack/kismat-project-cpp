const canvas = document.getElementById('map');
const ctx = canvas.getContext('2d');
const summary = document.getElementById('summary');
const buttons = {
  dijkstra: document.getElementById('btn-dijkstra'),
  astar: document.getElementById('btn-astar'),
  compare: document.getElementById('btn-compare'),
  traffic: document.getElementById('btn-traffic'),
  reset: document.getElementById('btn-reset'),
  reroute: document.getElementById('btn-reroute'),
};

const liveClock = document.getElementById('live-clock');
const liveTraffic = document.getElementById('live-traffic');
const liveReroute = document.getElementById('live-reroute');
const liveUpdates = document.getElementById('live-updates');
const activityState = document.getElementById('activity-state');
const activityLog = document.getElementById('activity-log');
const metricRoute = document.getElementById('metric-route');
const metricRouteDesc = document.getElementById('metric-route-desc');
const metricMap = document.getElementById('metric-map');
const metricMapDesc = document.getElementById('metric-map-desc');
const metricTraffic = document.getElementById('metric-traffic');
const metricTrafficDesc = document.getElementById('metric-traffic-desc');
const metricPerf = document.getElementById('metric-perf');
const metricPerfDesc = document.getElementById('metric-perf-desc');
const infoSrc = document.getElementById('info-src');
const infoDst = document.getElementById('info-dst');

const cols = 9;
const rows = 6;
const margin = 90;
const spacingX = 100;
const spacingY = 96;

const state = {
  source: -1,
  destination: -1,
  path: [],
  algorithm: 'None',
  algorithmTimeMs: 0,
  routeDistance: 0,
  routeTravelTime: 0,
  blockedRoads: 0,
  trafficEnabled: false,
  autoReroute: false,
  nodes: [],
  edges: [],
  prevTrafficTick: 0,
  bootTime: performance.now(),
  updateCount: 0,
  events: [],
  lastAction: 'Awaiting route selection',
  lastRerouteReason: 'Idle',
  // Benchmarking
  routeCount: 0,
  rerouteCount: 0,
  dijkstraTime: 0,
  dijkstraDistance: 0,
  dijkstraNodes: 0,
  astarTime: 0,
  astarDistance: 0,
  astarNodes: 0,
  benchmarkHistory: [],
  routeHistory: [],
};

function nodeId(x, y) {
  return y * cols + x;
}

function buildGraph() {
  state.nodes = [];
  state.edges = [];
  for (let y = 0; y < rows; y++) {
    for (let x = 0; x < cols; x++) {
      state.nodes.push({ id: nodeId(x, y), x: margin + x * spacingX, y: margin + y * spacingY });
    }
  }
  const addEdge = (a, b) => {
    const na = state.nodes[a];
    const nb = state.nodes[b];
    const weight = Math.hypot(na.x - nb.x, na.y - nb.y);
    state.edges.push({ a, b, baseWeight: weight, weight, blocked: false });
  };
  for (let y = 0; y < rows; y++) {
    for (let x = 0; x < cols; x++) {
      if (x + 1 < cols) addEdge(nodeId(x, y), nodeId(x + 1, y));
      if (y + 1 < rows) addEdge(nodeId(x, y), nodeId(x, y + 1));
    }
  }
}

function adjacencyList() {
  const adj = Array.from({ length: state.nodes.length }, () => []);
  for (const edge of state.edges) {
    adj[edge.a].push(edge);
    adj[edge.b].push({ a: edge.b, b: edge.a, baseWeight: edge.baseWeight, weight: edge.weight, blocked: edge.blocked, twin: edge });
  }
  return adj;
}

function heuristic(a, b) {
  const na = state.nodes[a];
  const nb = state.nodes[b];
  return Math.hypot(na.x - nb.x, na.y - nb.y);
}

function reconstruct(parent, target) {
  const path = [];
  let current = target;
  while (current !== -1) {
    path.push(current);
    current = parent[current];
  }
  return path.reverse();
}

function dijkstra(source, target) {
  const adj = adjacencyList();
  const dist = Array(state.nodes.length).fill(Infinity);
  const parent = Array(state.nodes.length).fill(-1);
  const visited = Array(state.nodes.length).fill(false);
  dist[source] = 0;

  for (let i = 0; i < state.nodes.length; i++) {
    let u = -1, best = Infinity;
    for (let j = 0; j < state.nodes.length; j++) {
      if (!visited[j] && dist[j] < best) {
        best = dist[j];
        u = j;
      }
    }
    if (u === -1 || u === target) break;
    visited[u] = true;
    for (const edge of adj[u]) {
      if (edge.blocked) continue;
      const v = edge.b;
      const alt = dist[u] + edge.weight;
      if (alt < dist[v]) {
        dist[v] = alt;
        parent[v] = u;
      }
    }
  }
  return { path: reconstruct(parent, target), cost: dist[target] };
}

function astar(source, target) {
  const adj = adjacencyList();
  const gScore = Array(state.nodes.length).fill(Infinity);
  const fScore = Array(state.nodes.length).fill(Infinity);
  const parent = Array(state.nodes.length).fill(-1);
  const open = new Set([source]);
  gScore[source] = 0;
  fScore[source] = heuristic(source, target);

  while (open.size) {
    let current = -1;
    let best = Infinity;
    for (const node of open) {
      if (fScore[node] < best) {
        best = fScore[node];
        current = node;
      }
    }
    if (current === -1 || current === target) break;
    open.delete(current);
    for (const edge of adj[current]) {
      if (edge.blocked) continue;
      const neighbor = edge.b;
      const tentative = gScore[current] + edge.weight;
      if (tentative < gScore[neighbor]) {
        parent[neighbor] = current;
        gScore[neighbor] = tentative;
        fScore[neighbor] = tentative + heuristic(neighbor, target);
        open.add(neighbor);
      }
    }
  }
  return { path: reconstruct(parent, target), cost: gScore[target] };
}

function pathMetrics(path) {
  let distance = 0;
  let blockedRoads = 0;
  for (let i = 1; i < path.length; i++) {
    const a = path[i - 1];
    const b = path[i];
    const edge = state.edges.find((e) => (e.a === a && e.b === b) || (e.a === b && e.b === a));
    if (!edge) continue;
    distance += edge.weight;
    if (edge.blocked) blockedRoads += 1;
  }
  return { distance, blockedRoads };
}

function setSummary(extra = '') {
  const html = [
    ['Source', state.source < 0 ? 'None' : state.source],
    ['Destination', state.destination < 0 ? 'None' : state.destination],
    ['Algorithm', state.algorithm],
    ['Algorithm Time', `${state.algorithmTimeMs.toFixed(2)} ms`],
    ['Route Distance', state.routeDistance.toFixed(0)],
    ['Travel Time', state.routeTravelTime.toFixed(0)],
    ['Blocked Roads', state.blockedRoads],
    ['Path Nodes', state.path.length],
    ['Status', extra || (state.autoReroute ? 'Auto reroute enabled' : 'Ready')],
  ];
  summary.innerHTML = html.map(([label, value]) => `<div class="summary-row"><span>${label}</span><strong>${value}</strong></div>`).join('');
}

function pushEvent(title, detail) {
  state.events.unshift({ title, detail, time: new Date() });
  state.events = state.events.slice(0, 5);
}

function renderActivity() {
  activityLog.innerHTML = state.events.map((entry) => {
    const time = entry.time.toLocaleTimeString([], { hour: '2-digit', minute: '2-digit', second: '2-digit' });
    return `<div class="activity-item"><strong>${entry.title}</strong><br>${entry.detail}<br><span>${time}</span></div>`;
  }).join('') || '<div class="activity-item"><strong>No activity yet</strong><br>Pick a source and destination to begin.</div>';
}

function updateDashboardLive() {
  const now = new Date();
  liveClock.textContent = now.toLocaleTimeString([], { hour: '2-digit', minute: '2-digit', second: '2-digit' });
  liveTraffic.textContent = state.trafficEnabled ? 'ON' : 'OFF';
  liveReroute.textContent = state.autoReroute ? 'ACTIVE' : 'IDLE';
  liveUpdates.textContent = String(state.updateCount);
  activityState.textContent = state.lastAction;

  infoSrc.textContent = state.source >= 0 ? `Node ${state.source}` : 'None';
  infoDst.textContent = state.destination >= 0 ? `Node ${state.destination}` : 'None';

  metricRoute.textContent = state.path.length > 1 ? `${state.routeDistance.toFixed(0)} units` : 'Ready';
  metricRouteDesc.textContent = state.path.length > 1 ? `${state.path.length} nodes via ${state.algorithm}` : 'No active route';
  metricMap.textContent = state.source >= 0 && state.destination >= 0 ? 'Selected' : 'None';
  metricMapDesc.textContent = state.source >= 0 && state.destination >= 0 ? `S${state.source} → D${state.destination}` : 'Select algorithm to begin';
  metricTraffic.textContent = state.trafficEnabled ? `Active (${state.blockedRoads} blocked)` : 'Paused';
  metricTrafficDesc.textContent = `${state.blockedRoads} roads blocked. Auto: ${state.autoReroute ? 'ON' : 'OFF'}`;
  metricPerf.textContent = `${state.algorithmTimeMs.toFixed(2)}ms`;
  metricPerfDesc.textContent = state.path.length > 1 ? `Time: ${state.routeTravelTime.toFixed(0)} units` : 'Algorithm execution time';

  renderActivity();
}

function updateDashboard() {
  // System Stats
  const uptime = Math.floor((performance.now() - state.bootTime) / 1000);
  document.getElementById('uptime').textContent = `${uptime}s`;
  document.getElementById('route-count').textContent = state.routeCount;
  document.getElementById('reroute-count').textContent = state.rerouteCount;
  document.getElementById('frame-count').textContent = state.updateCount;
  
  // Algorithm metrics
  document.getElementById('dijkstra-time').textContent = state.dijkstraTime > 0 ? `${state.dijkstraTime.toFixed(2)} ms` : '-- ms';
  document.getElementById('dijkstra-dist').textContent = state.dijkstraDistance > 0 ? `${state.dijkstraDistance.toFixed(0)} units` : '-- units';
  document.getElementById('dijkstra-nodes').textContent = state.dijkstraNodes > 0 ? `${state.dijkstraNodes}` : '--';
  
  document.getElementById('astar-time').textContent = state.astarTime > 0 ? `${state.astarTime.toFixed(2)} ms` : '-- ms';
  document.getElementById('astar-dist').textContent = state.astarDistance > 0 ? `${state.astarDistance.toFixed(0)} units` : '-- units';
  document.getElementById('astar-nodes').textContent = state.astarNodes > 0 ? `${state.astarNodes}` : '--';
  
  // Performance Benchmark
  if (state.benchmarkHistory.length > 0) {
    const avg = state.benchmarkHistory.reduce((a, b) => a + b, 0) / state.benchmarkHistory.length;
    const fastest = Math.min(...state.benchmarkHistory);
    const slowest = Math.max(...state.benchmarkHistory);
    document.getElementById('benchmark-avg-time').textContent = `${avg.toFixed(2)}ms`;
    document.getElementById('benchmark-fastest').textContent = `${fastest.toFixed(2)}ms`;
    document.getElementById('benchmark-slowest').textContent = `${slowest.toFixed(2)}ms`;
    document.getElementById('benchmark-summary').textContent = 
      `${state.benchmarkHistory.length} computations | Avg: ${avg.toFixed(2)}ms | Range: ${fastest.toFixed(2)}ms - ${slowest.toFixed(2)}ms`;
  }
  
  // Traffic Analysis
  const totalEdges = state.edges.length;
  const blockedCount = state.edges.filter(e => e.blocked).length;
  const congestionPercent = Math.round((blockedCount / totalEdges) * 100);
  const impact = blockedCount === 0 ? 'Low' : blockedCount < 5 ? 'Medium' : 'High';
  document.getElementById('traffic-blocked').textContent = `${blockedCount} / ${totalEdges}`;
  document.getElementById('traffic-congestion').textContent = `${congestionPercent}%`;
  document.getElementById('traffic-impact').textContent = impact;
  
  // Route History
  const historyHtml = state.routeHistory.length > 0 
    ? state.routeHistory.slice(-5).reverse().map(r => 
        `<div style="padding: 8px; background: rgba(10, 15, 30, 0.8); border-left: 2px solid var(--neon-green); color: var(--text); font-size: 0.85rem;"><strong>${r.algo}</strong> @ ${r.timestamp} - ${r.time.toFixed(2)}ms - ${r.distance.toFixed(0)}u - ${r.nodes}n</div>`
      ).join('')
    : '<div style="padding: 8px; background: rgba(10, 15, 30, 0.8); border-left: 2px solid var(--muted); color: var(--muted); font-size: 0.85rem;">No routes computed yet</div>';
  document.getElementById('route-history').innerHTML = historyHtml;
}

function randomizeTraffic() {
  let changed = 0;
  for (const edge of state.edges) {
    const roll = Math.random();
    if (roll < 0.07) {
      edge.blocked = true;
      edge.weight = edge.baseWeight * 6;
      changed += 1;
    } else if (roll < 0.25) {
      edge.blocked = false;
      edge.weight = edge.baseWeight * (1 + Math.random() * 1.5);
      changed += 1;
    } else {
      edge.blocked = false;
      edge.weight = edge.baseWeight;
    }
  }
  state.updateCount += 1;
  state.lastAction = `Traffic refresh ${state.updateCount}`;
  state.lastRerouteReason = `Traffic updated (${changed} roads affected)`;
  pushEvent('Traffic updated', `${changed} roads changed state.`);
}

function resetTraffic() {
  for (const edge of state.edges) {
    edge.blocked = false;
    edge.weight = edge.baseWeight;
  }
  state.updateCount += 1;
  state.lastAction = 'Traffic reset';
  state.lastRerouteReason = 'Traffic cleared';
}

function recompute(algo) {
  if (state.source < 0 || state.destination < 0) {
    setSummary('Pick source and destination nodes first');
    state.lastAction = 'Waiting for route selection';
    return;
  }
  const t0 = performance.now();
  const result = algo === 'dijkstra' ? dijkstra(state.source, state.destination) : astar(state.source, state.destination);
  const t1 = performance.now();
  state.algorithm = algo === 'dijkstra' ? 'Dijkstra' : 'A*';
  state.algorithmTimeMs = t1 - t0;
  state.path = result.path;
  const metrics = pathMetrics(state.path);
  state.routeDistance = metrics.distance;
  state.routeTravelTime = metrics.distance;
  state.blockedRoads = state.edges.filter((e) => e.blocked).length;
  state.lastAction = `${state.algorithm} route computed`;
  state.lastRerouteReason = 'Manual calculation';
  
  // Track benchmarks
  state.routeCount += 1;
  state.benchmarkHistory.push(state.algorithmTimeMs);
  state.routeHistory.push({
    algo: state.algorithm,
    time: state.algorithmTimeMs,
    distance: state.routeDistance,
    nodes: state.path.length,
    timestamp: new Date().toLocaleTimeString()
  });
  
  // Update algorithm-specific tracking
  if (algo === 'dijkstra') {
    state.dijkstraTime = state.algorithmTimeMs;
    state.dijkstraDistance = state.routeDistance;
    state.dijkstraNodes = state.path.length;
  } else {
    state.astarTime = state.algorithmTimeMs;
    state.astarDistance = state.routeDistance;
    state.astarNodes = state.path.length;
  }
  
  pushEvent('Route computed', `${state.algorithm} finished in ${state.algorithmTimeMs.toFixed(2)} ms.`);
  setSummary();
  updateDashboard();
}

function compare() {
  if (state.source < 0 || state.destination < 0) {
    setSummary('Pick source and destination nodes first');
    return;
  }
  const d0 = performance.now();
  const dijkstraResult = dijkstra(state.source, state.destination);
  const d1 = performance.now();
  const a0 = performance.now();
  const astarResult = astar(state.source, state.destination);
  const a1 = performance.now();
  const dijkstraTime = d1 - d0;
  const astarTime = a1 - a0;
  
  state.path = astarResult.path;
  state.algorithm = 'Compare';
  state.algorithmTimeMs = astarTime;
  const metrics = pathMetrics(state.path);
  state.routeDistance = metrics.distance;
  state.routeTravelTime = metrics.distance;
  state.blockedRoads = state.edges.filter((e) => e.blocked).length;
  state.lastAction = 'Comparing algorithms';
  state.lastRerouteReason = 'Manual comparison';
  
  // Track benchmarks for both algorithms
  state.routeCount += 1;
  state.dijkstraTime = dijkstraTime;
  state.dijkstraDistance = metrics.distance;
  state.dijkstraNodes = dijkstraResult.path.length;
  state.astarTime = astarTime;
  state.astarDistance = metrics.distance;
  state.astarNodes = astarResult.path.length;
  state.benchmarkHistory.push(dijkstraTime, astarTime);
  state.routeHistory.push({
    algo: 'Dijkstra',
    time: dijkstraTime,
    distance: metrics.distance,
    nodes: dijkstraResult.path.length,
    timestamp: new Date().toLocaleTimeString()
  }, {
    algo: 'A*',
    time: astarTime,
    distance: metrics.distance,
    nodes: astarResult.path.length,
    timestamp: new Date().toLocaleTimeString()
  });
  
  pushEvent('Comparison run', `Dijkstra and A* evaluated on the same selection.`);
  setSummary(`Dijkstra ${dijkstraResult.path.length} nodes in ${dijkstraTime.toFixed(2)} ms; A* ${astarResult.path.length} nodes in ${astarTime.toFixed(2)} ms`);
  updateDashboard();
}

function nodeNear(x, y) {
  let best = -1;
  let bestD = Infinity;
  for (const node of state.nodes) {
    const d = (node.x - x) ** 2 + (node.y - y) ** 2;
    if (d < bestD) {
      best = node.id;
      bestD = d;
    }
  }
  return best;
}

function drawText(text, x, y, color = '#eef2ff', size = 16) {
  ctx.fillStyle = color;
  ctx.font = `${size}px Inter, Segoe UI, sans-serif`;
  ctx.fillText(text, x, y);
}

function draw() {
  const w = canvas.width;
  const h = canvas.height;
  ctx.clearRect(0, 0, w, h);

  // Background glow.
  const bg = ctx.createLinearGradient(0, 0, 0, h);
  bg.addColorStop(0, '#10182b');
  bg.addColorStop(1, '#0a111c');
  ctx.fillStyle = bg;
  ctx.fillRect(0, 0, w, h);

  // Roads.
  ctx.lineWidth = 3;
  for (const edge of state.edges) {
    const a = state.nodes[edge.a];
    const b = state.nodes[edge.b];
    ctx.beginPath();
    ctx.moveTo(a.x, a.y);
    ctx.lineTo(b.x, b.y);
    ctx.strokeStyle = edge.blocked ? 'rgba(239,68,68,0.95)' : 'rgba(107,114,128,0.55)';
    ctx.stroke();
  }

  // Path.
  if (state.path.length > 1) {
    ctx.lineWidth = 6;
    ctx.beginPath();
    const first = state.nodes[state.path[0]];
    ctx.moveTo(first.x, first.y);
    for (let i = 1; i < state.path.length; i++) {
      const node = state.nodes[state.path[i]];
      ctx.lineTo(node.x, node.y);
    }
    ctx.strokeStyle = '#38bdf8';
    ctx.lineCap = 'round';
    ctx.lineJoin = 'round';
    ctx.stroke();
  }

  // Nodes.
  for (const node of state.nodes) {
    ctx.beginPath();
    ctx.arc(node.x, node.y, 7, 0, Math.PI * 2);
    ctx.fillStyle = '#ffffff';
    ctx.fill();
    ctx.lineWidth = 2;
    ctx.strokeStyle = '#0f172a';
    ctx.stroke();
    drawText(String(node.id), node.x + 10, node.y - 10, '#e5e7eb', 12);
  }

  if (state.source >= 0) {
    const node = state.nodes[state.source];
    ctx.beginPath();
    ctx.arc(node.x, node.y, 10, 0, Math.PI * 2);
    ctx.fillStyle = '#22c55e';
    ctx.fill();
  }
  if (state.destination >= 0) {
    const node = state.nodes[state.destination];
    ctx.beginPath();
    ctx.arc(node.x, node.y, 10, 0, Math.PI * 2);
    ctx.fillStyle = '#f472b6';
    ctx.fill();
  }

  // Status chip.
  ctx.fillStyle = 'rgba(15, 23, 42, 0.7)';
  ctx.fillRect(20, 20, 340, 92);
  ctx.strokeStyle = 'rgba(103,232,249,0.35)';
  ctx.strokeRect(20, 20, 340, 92);
  drawText(`ALGO: ${state.algorithm.toUpperCase()}`, 32, 48, '#67e8f9', 16);
  drawText(`TIME: ${state.algorithmTimeMs.toFixed(2)} MS`, 32, 70, '#e2e8f0', 16);
  drawText(`PATH NODES: ${state.path.length}`, 32, 92, '#e2e8f0', 16);
  drawText(`TRAFFIC: ${state.trafficEnabled ? 'ON' : 'OFF'} / AUTOREROUTE: ${state.autoReroute ? 'ON' : 'OFF'}`, 32, 114, '#e2e8f0', 14);
}

canvas.addEventListener('click', (event) => {
  const rect = canvas.getBoundingClientRect();
  const x = (event.clientX - rect.left) * (canvas.width / rect.width);
  const y = (event.clientY - rect.top) * (canvas.height / rect.height);
  const hit = nodeNear(x, y);
  if (state.source < 0 || (state.source >= 0 && state.destination >= 0)) {
    state.source = hit;
    state.destination = -1;
    state.path = [];
    state.lastAction = `Source selected ${hit}`;
    pushEvent('Source set', `Node ${hit} selected as source.`);
    setSummary('Source selected; pick destination');
  } else {
    state.destination = hit;
    state.lastAction = `Destination selected ${hit}`;
    pushEvent('Destination set', `Node ${hit} selected as destination.`);
    setSummary('Destination selected');
  }
  draw();
});

buttons.dijkstra.addEventListener('click', () => recompute('dijkstra'));
buttons.astar.addEventListener('click', () => recompute('astar'));
buttons.compare.addEventListener('click', compare);
buttons.traffic.addEventListener('click', () => {
  state.trafficEnabled = !state.trafficEnabled;
  if (state.trafficEnabled) {
    randomizeTraffic();
    if (state.autoReroute) recompute('astar');
  } else {
    resetTraffic();
    state.lastAction = 'Traffic disabled';
  }
  pushEvent('Traffic toggled', state.trafficEnabled ? 'Traffic simulation enabled.' : 'Traffic simulation disabled.');
  draw();
  setSummary();
});
buttons.reset.addEventListener('click', () => {
  state.source = -1;
  state.destination = -1;
  state.path = [];
  state.algorithm = 'None';
  state.algorithmTimeMs = 0;
  state.routeDistance = 0;
  state.routeTravelTime = 0;
  state.blockedRoads = 0;
  state.trafficEnabled = false;
  state.autoReroute = false;
  resetTraffic();
  state.events = [];
  state.lastAction = 'Dashboard reset';
  pushEvent('Reset', 'Map, route, and traffic state cleared.');
  draw();
  setSummary('Reset complete');
});
buttons.reroute.addEventListener('click', () => {
  state.autoReroute = !state.autoReroute;
  if (state.autoReroute && state.source >= 0 && state.destination >= 0) {
    recompute('astar');
  }
  state.lastAction = state.autoReroute ? 'Auto reroute enabled' : 'Auto reroute disabled';
  pushEvent('Auto reroute', state.autoReroute ? 'Real-time rerouting enabled.' : 'Real-time rerouting disabled.');
  draw();
  setSummary();
});

function tick(timestamp) {
  state.updateCount = Math.max(state.updateCount, Math.floor((timestamp - state.bootTime) / 1000));
  if (state.trafficEnabled && timestamp - state.prevTrafficTick > 1500) {
    state.prevTrafficTick = timestamp;
    randomizeTraffic();
    if (state.autoReroute && state.source >= 0 && state.destination >= 0) {
      state.rerouteCount += 1;
      recompute('astar');
      state.lastRerouteReason = 'Auto reroute after traffic update';
    }
  }
  if (state.source < 0 || state.destination < 0) {
    state.lastAction = state.source < 0 ? 'Waiting for source' : 'Waiting for destination';
  }
  draw();
  updateDashboardLive();
  requestAnimationFrame(tick);
}

buildGraph();
resetTraffic();
setSummary('Select a source and destination');
pushEvent('Dashboard ready', 'Live dashboard initialized and waiting for input.');
updateDashboardLive();
draw();
requestAnimationFrame(tick);
