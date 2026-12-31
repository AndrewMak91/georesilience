"""Clip Landsat surface temperature and QA bands to LA County (DS-03).

Run from the repo root with .venv active:  python scripts/fetch_landsat_lst.py
Needs GDAL's gdalwarp on the PATH. No compositing, cloud masking or statistics here.
"""

import csv
import os
import subprocess
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import planetary_computer
import pystac_client

STAC_URL = "https://planetarycomputer.microsoft.com/api/stac/v1"
OUT_DIR = Path("data/interim/landsat_lst")

# (STAC asset, name used in the output file, nodata value)
BANDS = [("lwir11", "ST_B10", "0"), ("qa_pixel", "QA_PIXEL", "1")]


def search_scenes():
    """Return the chosen STAC items (path 041; rows 036 and 037)."""
    # 037 is mostly ocean, so its scene-wide cloud score says little about the islands.
    # These dates have <=15% of land flagged cloud/shadow in QA_PIXEL on both islands.
    island_dates = {"2026-07-20", "2026-07-28", "2026-08-21", "2026-08-29", "2026-09-30"}

    catalog = pystac_client.Client.open(STAC_URL)
    search = catalog.search(
        collections=["landsat-c2-l2"],
        bbox=[-118.96, 32.74, -117.64, 34.83],
        datetime="2026-06-01/2026-09-30",
    )
    chosen = []
    for i in search.items():
        p = i.properties
        if p["landsat:wrs_path"] != "041":
            continue
        if p["landsat:wrs_row"] == "036" and p["eo:cloud_cover"] <= 10:
            chosen.append(i)
        if p["landsat:wrs_row"] == "037" and p["datetime"][:10] in island_dates:
            chosen.append(i)
    return chosen


def clip(href, nodata, out_path):
    """Clip one signed COG link to the county; raise if gdalwarp fails."""
    subprocess.run([
        "gdalwarp", "-q", "-overwrite", "-of", "GTiff",
        "-t_srs", "EPSG:32611", "-tr", "30", "30",
        "-te", "319395", "3623985", "441615", "3854505",
        "-r", "near",
        "-cutline", "data/interim/la_tracts_2026.gpkg",
        "-csql", "SELECT geom FROM la_tracts WHERE ALAND > 0",
        "-dstnodata", nodata, "-co", "COMPRESS=DEFLATE", "-co", "TILED=YES",
        "/vsicurl/" + href,
        str(out_path),
    ], check=True)


def fetch(job):
    """Clip one band of one scene, skipping files that are already done."""
    scene, (asset, name, nodata) = job
    final = OUT_DIR / f"{scene.id}_{name}.tif"
    if final.exists():
        return f"exists  {final.name}"
    # Write to a temporary name so an interrupted run never leaves a half-written .tif behind.
    partial = final.with_suffix(".part")
    signed = planetary_computer.sign(scene)
    clip(signed.assets[asset].href, nodata, partial)
    partial.rename(final)
    return f"clipped {final.name}"


def write_scene_list(scenes):
    """Record which scenes were used. Signed URLs expire, so only IDs are kept."""
    with open(OUT_DIR / "scenes.csv", "w", newline="") as f:
        writer = csv.writer(f)
        writer.writerow(["scene_id", "datetime_utc", "wrs_path", "wrs_row", "cloud_cover_pct", "stac_url"])
        for s in scenes:
            p = s.properties
            writer.writerow([s.id, p["datetime"], p["landsat:wrs_path"], p["landsat:wrs_row"],
                             p["eo:cloud_cover"], STAC_URL])


def main():
    os.environ["GDAL_DISABLE_READDIR_ON_OPEN"] = "EMPTY_DIR"
    OUT_DIR.mkdir(parents=True, exist_ok=True)
    scenes = sorted(search_scenes(), key=lambda s: s.id)
    print(f"{len(scenes)} scenes chosen")
    jobs = [(scene, band) for scene in scenes for band in BANDS]
    with ThreadPoolExecutor(max_workers=4) as pool:
        for message in pool.map(fetch, jobs):
            print(message)
    write_scene_list(scenes)


if __name__ == "__main__":
    main()
