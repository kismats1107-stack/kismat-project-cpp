#!/usr/bin/env python3
"""
Basic OSM XML -> nodes.csv / edges.csv converter (highway ways only).
Usage: python osm_to_csv.py input.osm out_dir
"""
import sys
import xml.etree.ElementTree as ET
from math import radians, cos

if len(sys.argv) < 3:
    print("Usage: osm_to_csv.py input.osm out_dir")
    sys.exit(1)

infile = sys.argv[1]
outdir = sys.argv[2].rstrip('/')

print('Parsing', infile)

nodes = {}

for event, elem in ET.iterparse(infile, events=('start',)):
    if elem.tag == 'node':
        nid = int(elem.attrib['id'])
        lat = float(elem.attrib['lat'])
        lon = float(elem.attrib['lon'])
        nodes[nid] = (lat, lon)
    # ways are handled in a second pass

# find bounding box
lats = [lat for (lat,lon) in nodes.values()]
lons = [lon for (lat,lon) in nodes.values()]
if not lats:
    print('No nodes found')
    sys.exit(1)
minlat, minlon = min(lats), min(lons)

scale = 111000.0  # approx meters per degree latitude

# write nodes.csv with simple equirectangular projection to meters then scaled to pixels
with open(outdir + '/nodes.csv', 'w') as nf:
    for nid, (lat,lon) in nodes.items():
        x = (lon - minlon) * scale * cos(radians(lat))
        y = (lat - minlat) * scale
        nf.write(f"{nid},{x:.2f},{y:.2f}\n")

# parse ways and output edges for ways tagged as highway
import xml.etree.ElementTree as ET
context = ET.iterparse(infile, events=('start','end'))
_, root = next(context)
with open(outdir + '/edges.csv', 'w') as ef:
    for event, elem in context:
        if event == 'end' and elem.tag == 'way':
            is_highway = False
            nds = []
            for ch in elem:
                if ch.tag == 'nd': nds.append(int(ch.attrib['ref']))
                if ch.tag == 'tag' and ch.attrib.get('k') == 'highway': is_highway = True
            if is_highway and len(nds) >= 2:
                for i in range(len(nds)-1):
                    a = nds[i]; b = nds[i+1]
                    if a in nodes and b in nodes:
                        (la, oa) = nodes[a]; (lb, ob) = nodes[b]
                        dx = (oa - minlon) * scale * cos(radians((la+lb)/2)) - (oa - minlon) * scale * cos(radians(la))
                        # simple euclidean in meters
                        dx = (oa - minlon) * scale * cos(radians(la)) - (ob - minlon) * scale * cos(radians(lb))
                        dy = (la - minlat) * scale - (lb - minlat) * scale
                        dist = ((dx*dx)+(dy*dy))**0.5
                        ef.write(f"{a},{b},{dist:.2f}\n")
            root.clear()

print('Wrote', outdir + '/nodes.csv', 'and', outdir + '/edges.csv')
