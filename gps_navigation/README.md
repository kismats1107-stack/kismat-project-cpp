# GPS Navigation Simulator

An **Intelligent GPS Navigation System** with both **desktop** and **web applications** featuring advanced pathfinding algorithms (Dijkstra & A*), real-time traffic simulation, and interactive visualization.

## 🚀 Quick Start

### Web App (Recommended - No Installation Required)

**Windows:**
```bash
run-web-app.bat
```

**macOS/Linux:**
```bash
chmod +x run-web-app.sh
./run-web-app.sh
```

Then open **http://localhost:8000** in your browser.

### Desktop App (C++ SFML)

**Windows:**
```bash
build-desktop-app.bat
```

**macOS/Linux:**
```bash
chmod +x build-desktop-app.sh
./build-desktop-app.sh
```

---

## 📋 Project Structure

```
gps_navigation/
├── web/                          # Web application (JavaScript, HTML, CSS)
│   ├── index.html               # Main dashboard
│   ├── app.js                   # Simulation engine & UI controller
│   └── style.css                # Professional dark theme styling
│
├── src/                         # Desktop application (C++17)
│   ├── main.cpp                 # Entry point & event loop
│   ├── Graph.hpp/cpp            # City graph data structure
│   ├── Pathfinding.hpp/cpp      # Dijkstra & A* algorithms
│   ├── Simulator.hpp/cpp        # Traffic simulation
│   ├── MapRenderer.hpp/cpp      # SFML visualization
│   └── MapLoader.hpp/cpp        # CSV map loader
│
├── scripts/
│   └── osm_to_csv.py           # OpenStreetMap → CSV converter
│
├── data/sample_map/            # Sample 3×3 city grid
│   ├── nodes.csv
│   └── edges.csv
│
├── CMakeLists.txt              # Build configuration
├── README.md                   # This file
├── run-web-app.bat/.sh         # Web app launcher
└── build-desktop-app.bat/.sh   # Desktop app builder

```

---

## ✨ Features

### Shared Features (Both Apps)
- ✅ **Interactive city map** with 54 nodes on a 9×6 grid
- ✅ **Dijkstra algorithm** - guaranteed shortest path
- ✅ **A* algorithm** - heuristic-guided pathfinding
- ✅ **Real-time traffic simulation** with dynamic blockages (7%) and congestion (25%)
- ✅ **Automatic rerouting** when traffic conditions change
- ✅ **Algorithm comparison** - run both and compare execution time
- ✅ **Performance metrics** - execution time (ms), route distance, blocked roads
- ✅ **Activity feed** - real-time event logging

### Web App (Browser)
- 🌐 No installation required - runs instantly
- 📊 Professional dark-themed dashboard with 4 metric cards
- 📍 Real-time map visualization with HTML5 Canvas
- 🔄 Continuous metric updates (clock, traffic state, reroute status)
- ⚡ Responsive layout (desktop & tablet friendly)
- 🎨 Grid-based map background with geometric design

### Desktop App (C++ SFML)
- 🖥️ Native Windows/macOS/Linux application
- 🎮 Real-time SFML rendering with smooth animations
- 📐 Vector graphics with precise node positioning
- ⌨️ Keyboard shortcuts for quick control
- 🎨 Color-coded edges (red=blocked, gray=normal, blue=path)
- 📈 On-screen HUD with live statistics

---

## 🎮 How to Use

### Web App Controls

1. **Set Route:**
   - Click on any node to set SOURCE (first click)
   - Click on another node to set DESTINATION (second click)

2. **Compute Route:**
   - Click **"Run Dijkstra"** - shortest path guaranteed
   - Click **"Run A*"** - optimized pathfinding
   - Click **"Compare"** - runs both and shows timing comparison

3. **Simulate Traffic:**
   - Click **"Toggle Traffic"** to enable/disable traffic simulation
   - Routes will automatically recalculate (if auto-reroute enabled)
   - Watch the **Traffic Engine** metric for live updates

4. **Monitor Dashboard:**
   - **Route Intelligence** - distance, time, path nodes, blocked roads
   - **Map Mode** - grid size and optimization algorithm
   - **Traffic Engine** - current state and congestion percentage
   - **Performance** - algorithm execution time in milliseconds

### Desktop App Controls

| Key | Action |
|-----|--------|
| **Left Click** | Set source (1st), then destination (2nd) |
| **D** | Run Dijkstra |
| **A** | Run A* |
| **T** | Toggle traffic simulation |
| **R** | Reset traffic and clear route |
| **Space** | Compare both algorithms |
| **Buttons** | Click on-screen buttons for same actions |

---

## 🛠️ Installation & Building

### Prerequisites

#### Web App
- **Python 3** (for local server)
  - Windows: https://www.python.org/downloads/
  - macOS: `brew install python3`
  - Linux: `apt-get install python3`

#### Desktop App
- **CMake** (build system)
  - Windows: https://cmake.org/download/
  - macOS: `brew install cmake`
  - Linux: `apt-get install cmake`

- **C++ Compiler** (C++17 or later)
  - Windows: Visual Studio Community (includes compiler)
  - macOS: `xcode-select --install`
  - Linux: `apt-get install build-essential`

- **SFML 2.5** (graphics library)
  - Windows: Download from https://www.sfml-dev.org/ (install to C:\SFML)
  - macOS: `brew install sfml`
  - Linux: `apt-get install libsfml-dev`

### Build Instructions

#### Windows

**Web App:**
```bash
run-web-app.bat
```

**Desktop App:**
```bash
build-desktop-app.bat
```

#### macOS

**Web App:**
```bash
chmod +x run-web-app.sh
./run-web-app.sh
```

**Desktop App:**
```bash
chmod +x build-desktop-app.sh
./build-desktop-app.sh
```

#### Linux

Same as macOS above.

---

## 🌍 Using Real Maps (OpenStreetMap)

The project includes a converter to import real city data from OpenStreetMap.

### Step 1: Export OSM Data
1. Go to https://overpass-turbo.eu/
2. Search for your city (e.g., `New York`)
3. Export as `.osm` file

### Step 2: Convert to CSV
```bash
python scripts/osm_to_csv.py your_export.osm data/my_city
```

### Step 3: Run Simulator
The simulator will automatically load `data/my_city/nodes.csv` and `data/my_city/edges.csv`.

---

## 📊 Algorithm Details

### Dijkstra's Algorithm
- **Time Complexity:** O((V + E) log V)
- **Guarantee:** Finds shortest path in weighted graphs
- **When to use:** Accurate shortest routes, no obstacles

### A* Algorithm
- **Time Complexity:** O((V + E) log V)
- **Heuristic:** Euclidean distance to destination
- **Guarantee:** Finds shortest path (with admissible heuristic)
- **When to use:** Faster than Dijkstra on realistic maps, great for large graphs

### Traffic Simulation
- Every 1.5 seconds: random edge state changes
- **7% chance** → blocked (5x slower)
- **25% chance** → congested (1-2.5x slower)
- **68% chance** → clear/normal speed

### Auto-Rerouting
When traffic is enabled and a blockage appears on current route:
- System detects route degradation
- Automatically recomputes with selected algorithm
- Updates map and metrics in real-time
- Logs event to activity feed

---

## 🎨 Dashboard Breakdown

### Header Section
- **Live Clock** - Current time (updates every second)
- **Traffic Status** - On/Off indicator
- **Reroute Status** - Active/Idle
- **System Version** - Build identifier

### Metric Cards
1. **Route Intelligence** (Cyan)
   - Distance, travel time, path nodes, blocked roads

2. **Map Mode** (Green)
   - Grid size, algorithm type, node count

3. **Traffic Engine** (Red)
   - Traffic state, congestion percentage, active blockages

4. **Performance** (Yellow)
   - Algorithm execution time (ms)
   - Memory usage estimate
   - Update frequency

### Mission Control Panel
Six control buttons:
- Run Dijkstra
- Run A*
- Toggle Traffic
- Reset
- Auto-Reroute
- Compare Algorithms

### Live Map Canvas
- White nodes (54 total on 9×6 grid)
- Gray edges (normal roads)
- Red edges (blocked roads)
- Blue path (computed route)
- Green circle (source node)
- Magenta circle (destination node)

### Route Intelligence Panel
- Real-time summary (9 rows of metrics)
- Activity feed (5 most recent events with timestamps)
- Legend (edge colors and symbols)

---

## 🚀 Deployment

### Web App - GitHub Pages

1. Fork this repository to GitHub
2. Enable GitHub Pages in repository settings
3. Point to `main` branch `/web` folder
4. Access at `https://yourusername.github.io/gps-navigation/`

### Web App - Cloud Deployment

**AWS S3 + CloudFront:**
```bash
aws s3 sync web/ s3://your-bucket/ --acl public-read
```

**Netlify (Drag & Drop):**
- Drag the `web/` folder to netlify.com

**Vercel:**
```bash
npm i -g vercel
vercel --prod
```

### Desktop App - Standalone Executable

**Windows:**
- Build with: `build-desktop-app.bat`
- Create installer with NSIS or InnoSetup
- Include SFML DLLs alongside executable

**macOS:**
- Use `cpack` to create .dmg:
```bash
cd build
cpack -G DragNDrop
```

**Linux:**
- Create AppImage or .deb package

---

## 🧪 Testing

### Test Route Computation
1. Select two nodes
2. Click "Run Dijkstra"
3. Verify:
   - Path is drawn in blue
   - Summary shows route distance
   - Execution time is reasonable (<10ms)

### Test Traffic Simulation
1. Compute a route
2. Toggle traffic ON
3. Wait 2-3 seconds
4. Watch for:
   - Edges turning red (blocked)
   - Route recalculating if auto-reroute enabled
   - Activity feed logging events

### Test Algorithm Comparison
1. Select source/destination
2. Click "Compare"
3. View timing in summary:
   - Both algorithms should find same path
   - A* typically faster on large graphs
   - Dijkstra more consistent on small graphs

---

## 📝 Configuration

### Changing Map Size
**Web App** - Edit [web/app.js](web/app.js#L20):
```javascript
const GRID_COLS = 9;      // Number of horizontal nodes
const GRID_ROWS = 6;      // Number of vertical nodes
```

**Desktop App** - Edit [src/main.cpp](src/main.cpp#L45):
```cpp
const int GRID_WIDTH = 10;
const int GRID_HEIGHT = 7;
```

### Traffic Parameters
**Web App** - Edit [web/app.js](web/app.js#L250):
```javascript
const BLOCK_CHANCE = 0.07;      // 7% blockage
const CONGESTION_CHANCE = 0.25; // 25% congestion
```

**Desktop App** - Edit [src/Simulator.cpp](src/Simulator.cpp#L30):
```cpp
const float BLOCK_CHANCE = 0.07f;
const float CONGESTION_CHANCE = 0.25f;
```

---

## 🐛 Troubleshooting

### Web App won't start
- **Issue:** "Python not found"
- **Solution:** Install Python 3 from https://www.python.org/downloads/

### Desktop App build fails
- **Issue:** "CMake not found"
- **Solution:** Install CMake from https://cmake.org/download/

- **Issue:** "SFML not found"
- **Solution:** Install SFML 2.5, ensure it's in system PATH or at `C:\SFML` (Windows)

### Poor performance on large maps
- **Issue:** Slow rendering or high CPU usage
- **Solution:** Reduce grid size or use desktop app (SFML is more efficient than Canvas)

### Algorithms giving different paths
- **Issue:** Dijkstra and A* return different routes
- **Solution:** Both are valid! Graph may have multiple shortest paths. Verify both have same distance.

---

## 📚 References

- **SFML Documentation:** https://www.sfml-dev.org/documentation/
- **Dijkstra Algorithm:** https://en.wikipedia.org/wiki/Dijkstra%27s_algorithm
- **A* Algorithm:** https://en.wikipedia.org/wiki/A*_search_algorithm
- **OpenStreetMap:** https://www.openstreetmap.org/

---

## 📄 License

Educational project - use freely for learning and development.

---

## 🎯 Next Steps

- [ ] Load real city map via OSM converter
- [ ] Test desktop app on target machine with SFML
- [ ] Deploy web app to cloud (GitHub Pages / Netlify)
- [ ] Add mobile app version (React Native)
- [ ] Implement route export/sharing
- [ ] Add benchmarking suite for algorithm comparison

---

**Made with ❤️ for GPS navigation enthusiasts!**
