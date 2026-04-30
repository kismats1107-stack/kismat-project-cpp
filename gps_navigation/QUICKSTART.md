# Quick Start Guide

## 🎯 Choose Your Version

### Option 1: Web App (Recommended for Quick Testing)

**No installation needed!** Just run one command:

#### Windows:
```bash
run-web-app.bat
```

#### macOS/Linux:
```bash
chmod +x run-web-app.sh
./run-web-app.sh
```

Then open your browser to: **http://localhost:8000**

**⏱️ Time to start:** ~5 seconds

---

### Option 2: Desktop App (Full Native Experience)

Requires SFML and CMake to be installed.

#### Windows:
```bash
build-desktop-app.bat
```

#### macOS/Linux:
```bash
chmod +x build-desktop-app.sh
./build-desktop-app.sh
```

**⏱️ Time to start:** ~2-5 minutes (first build only)

---

## 🕹️ Using the App

### 1. Select a Route
- **Click on a node** (white circle with number) → becomes SOURCE (green highlight)
- **Click on another node** → becomes DESTINATION (magenta highlight)

### 2. Compute a Path
- **"Run Dijkstra"** → shortest guaranteed path
- **"Run A*"** → faster pathfinding with heuristic
- **"Compare"** → run both and see timing comparison

### 3. Watch Traffic Simulation
- **"Toggle Traffic"** → random blockages appear on edges
- **Auto-Reroute** (if enabled) → path recalculates in real-time
- **Activity Feed** → logs all events with timestamps

### 4. Monitor Metrics
- **Route Intelligence** → distance, nodes, blocked roads
- **Performance** → algorithm execution time in milliseconds

---

## 📊 What to Try First

### Test 1: Basic Route Computation
1. Click node **0** (top-left)
2. Click node **53** (bottom-right)
3. Click **"Run Dijkstra"**
4. Observe: Blue path appears, distance calculated, time shown in ms

### Test 2: Algorithm Comparison
1. Keep source/destination from Test 1
2. Click **"Compare"**
3. Observe: Both paths calculated, both should be the same distance
4. Check times in summary - A* often faster

### Test 3: Traffic Simulation
1. Keep current route
2. Click **"Toggle Traffic"**
3. Wait 2-3 seconds
4. Observe: Some edges turn red (blocked), activity feed logs events
5. If auto-reroute enabled, path updates automatically

---

## ⚙️ Prerequisites Check

### Web App
- ✅ Python 3 installed? 
  - **Yes:** Ready to go!
  - **No:** Download from https://www.python.org/downloads/

### Desktop App
- ✅ CMake installed?
- ✅ C++ compiler installed? (Visual Studio / Xcode / GCC)
- ✅ SFML 2.5 installed?
  - **Windows:** Get from https://www.sfml-dev.org/download.php
  - **macOS:** `brew install sfml`
  - **Linux:** `apt-get install libsfml-dev`

---

## 🐛 Quick Troubleshooting

| Problem | Solution |
|---------|----------|
| "Python not found" | Install from https://www.python.org/downloads/ |
| "CMake not found" | Install from https://cmake.org/download/ |
| "SFML not found" | Install SFML 2.5, ensure in PATH |
| App won't start | Check terminal for error messages |
| Web app slow | Use desktop app (SFML is faster) |

---

## 💡 Pro Tips

- **Keyboard shortcuts (desktop):** D=Dijkstra, A=A*, T=Traffic, R=Reset
- **Grid size:** 9×6 = 54 nodes, 81 edges
- **Fastest algorithm:** A* (typically 2-3x faster than Dijkstra)
- **Traffic chance:** 7% blocked, 25% congested, 68% clear

---

## 🚀 Next Steps

1. **Load real maps:** Use `scripts/osm_to_csv.py` to import OpenStreetMap data
2. **Deploy web app:** GitHub Pages, Netlify, or Vercel (see README)
3. **Build desktop app:** Package as .exe or .dmg for distribution
4. **Customize:** Modify grid size, traffic parameters in config files

---

**Happy navigation! 🗺️**
