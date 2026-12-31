# Data source register

Fill one row per dataset **before** using it. Verify licenses on the source page; do not assume.

| ID | Indicator | Dataset | Publisher | Vintage | Format | Unit / CRS | License / attribution | Redistributable sample? | Notes |
|---|---|---|---|---|---|---|---|---|---|
| DS-01 | Boundaries | TIGER/Line census tracts | U.S. Census Bureau | 2026 TIGER/Line (2020-based tracts) | Shapefile | EPSG:4269 (NAD83) | Not copyrighted; free to use, but acknowledge the U.S. Census Bureau as source; "TIGER/Line" is a registered trademark (2026 tract file metadata) | Yes, clipped sample; credit the U.S. Census Bureau (TIGER/Line terms) | Join key `GEOID` (11 digits). LA County tract GEOIDs identical in 2020, 2024 and 2026 files (2,498 tracts, checked 2026-11-20). Downloaded 2026-12-23. URL: https://www2.census.gov/geo/tiger/TIGER2026/TRACT/tl_2026_06_tract.zip |
| DS-02 | V (vulnerability) | ACS 5-year detailed tables C17002 (ratio of income to poverty level) and B25044 (tenure by vehicles available), block group | U.S. Census Bureau | ACS 2020–2024 5-year (released 2026-01-29; newest 5-year as of 2026-11-20) | Bulk files (no API; see access note) | counts | No license statement found on Census pages; cite "U.S. Census Bureau", table name, product, vintage, URL, access date (https://www.census.gov/about/policies/citation.html) | Probably yes, with citation; no explicit license found (R10) | Only for fields not in the 2020 Census. Join key `GEOID` (12 digits) = first 12 digits of a block's `GEOID20`. Both tables confirmed at block group (summary level 150) in the 2020–2024 ACS 5-year table-based summary file; fallback is tract level (ADR 0003). Keep margins of error (larger at block group); use 2020-based geography. Census Data API now requires a key; the summary files do not. LA County block-group GEOIDs identical in 2020, 2024 and 2026 TIGER files (6,591). Downloaded 2026-12-23; 6,591 LA County block groups in both tables, GEOIDs match TIGER 2024. URL: https://www2.census.gov/programs-surveys/acs/summary_file/2024/table-based-SF/data/5YRData/ (`acsdt5y2024-c17002.dat`, `acsdt5y2024-b25044.dat`) |
| DS-09 | V + population weights | 2020 Census Demographic and Housing Characteristics (DHC), block level | U.S. Census Bureau | 2020 | Bulk files (no API; see access note) | counts | No license statement found on Census pages; cite as for DS-02 | Probably yes, with citation; no explicit license found (R10) | Confirmed block-level tables (2020 Census Data Product Crosswalk, May 2023): **P1** total population; **P12** sex by age, 65+ = cells 20–25 (male) + 44–49 (female); 65+ living alone = **P19** cell 3 (1-person households with a person 65+; chosen over the equivalent H14 cells 22, 31, 56, 65, ADR 0003). Block counts carry differential-privacy noise; use summed to hexes, not per block. Join key `GEOID20` (15 digits). Downloaded 2026-12-24 (ca2020.dhc.zip). Geographic header (cageo2020.dhc) linked to segments 5 (P1), 6 (P12) and 15 (P19) on `LOGRECNO`; blocks are summary level 100, and header GEOCODE = `GEOID20`. LA County: 91,626 blocks, none missing from any segment; P1 sums to 10,014,009 (matches the county's 2020 population); 65+ = 1,453,950; 65+ living alone = 296,918. Extract: data/interim/dhc2020_la_blocks.csv. URL: https://www2.census.gov/programs-surveys/decennial/2020/data/demographic-and-housing-characteristics-file/California/ |
| DS-10 | Population allocation | TIGER/Line 2020 census blocks | U.S. Census Bureau | 2026 TIGER/Line release of the 2020 tabulation blocks (`tabblock20`) | Shapefile | EPSG:4269 (NAD83) | Same TIGER/Line terms as DS-01 (verified on the 2020 and 2026 tract metadata; block file metadata not yet checked) | Yes, clipped sample; credit the U.S. Census Bureau (TIGER/Line terms) | Use the internal point (`INTPTLAT20`, `INTPTLON20`), which is guaranteed inside the block, rather than a computed centroid. Downloaded 2026-12-24. The 2026 file has `GEOID20`, `INTPTLAT20` and `INTPTLON20`, with no blank internal points in LA County; its 91,626 LA County blocks match the DHC block set exactly, so the 2020 file (TIGER2020/TABBLOCK20/tl_2020_06_tabblock20.zip) was not needed. Extract: data/interim/tabblock20_la.gpkg (EPSG:4269). URL: https://www2.census.gov/geo/tiger/TIGER2026/TABBLOCK20/tl_2026_06_tabblock20.zip |
| DS-03 | H (heat) | Landsat Collection 2 Level-2 surface temperature (summer, low cloud) | USGS (via a STAC catalog) | Collection 2 (current), Landsat 8–9, summer 2026 scenes; 12 scenes, listed below | Cloud-Optimized GeoTIFF | Kelvin (scaled) | "No restrictions on the use of Landsat products" (USGS). Cite: EROS Center (2020), Landsat 8-9 OLI/TIRS Level-2, Collection 2, https://doi.org/10.5066/P9OGBGM6. Optional credit: "Landsat Collection 2 Level-2 image courtesy of the U.S. Geological Survey" | Yes, clipped sample ("no restrictions on the use of Landsat products"); cite the DOI | LST ≠ air temperature; record scene IDs, dates, STAC endpoint. Scaling: K = DN × 0.00341802 + 149.0, fill value 0; ST missing where ASTER GED is missing. Product page: https://www.usgs.gov/landsat-missions/landsat-collection-2-surface-temperature . Downloaded 2026-12-30 with `scripts/fetch_landsat_lst.py` from Planetary Computer (STAC: https://planetarycomputer.microsoft.com/api/stac/v1, collection landsat-c2-l2). 12 scenes, path 041, 2026. Row 036 (scene cloud ≤10%): Jun 10, Jul 28, Aug 5, Aug 21, Sep 14, Sep 22, Sep 30. Row 037 (≤15% of land flagged cloud/shadow in `QA_PIXEL` on both islands): Jul 20, Jul 28, Aug 21, Aug 29, Sep 30. `ST_B10` and `QA_PIXEL` clipped to county tracts with land, EPSG:32611, 30 m, in data/interim/landsat_lst/ (scene IDs in `scenes.csv`). All county land has LST, including Catalina and San Clemente; about 0.04% is flagged cloud/shadow in every scene. Not cloud-masked. Late-morning snapshot: Landsat 8-9 pass over LA County at about 11:30 a.m. PDT, so LST shows neither the usual afternoon peak nor overnight heat. Relative differences between places may change at other times of day. |
| DS-04 | G (green space) | NLCD tree canopy cover | USFS / MRLC | | GeoTIFF | % canopy, 30 m | | | Alternative: NDVI from the same Landsat scenes |
| DS-05 | (optional) | CDC/ATSDR Social Vulnerability Index | CDC/ATSDR | | CSV/SHP | percentile | | | Could replace a custom V; check tract vintage |
| DS-06 | ML feature | NLCD impervious surface | USGS / MRLC | | GeoTIFF | % impervious, 30 m | | | Used in M5 ML model |
| DS-08 | Unit of analysis | H3 hexagonal grid, resolution 8 (generated with `h3-py`) | Uber H3 (open source) | | GeoPackage (generated) | EPSG:4326 cells | Apache-2.0 library | Yes (generated) | Clipped to LA County; ID field `h3_id` |
| DS-07 | Validation outcome | Heat-related ER visits / EMS heat calls, or urban heat campaign air temperature | State/county health dept, or city/NOAA campaign | | CSV/SHP | count/rate or °C | | | Must be independent of LST; record geographic level and suppression rules |

## DS-03 Scene ID List

- LC08_L2SP_041036_20260805_02_T1
- LC08_L2SP_041036_20260821_02_T1
- LC08_L2SP_041036_20260922_02_T1
- LC08_L2SP_041037_20260720_02_T1
- LC08_L2SP_041037_20260821_02_T1
- LC09_L2SP_041036_20260610_02_T1
- LC09_L2SP_041036_20260728_02_T1
- LC09_L2SP_041036_20260914_02_T1
- LC09_L2SP_041036_20260930_02_T1
- LC09_L2SP_041037_20260728_02_T1
- LC09_L2SP_041037_20260829_02_T1
- LC09_L2SP_041037_20260930_02_T1

## Candidate vulnerability fields (pick 2–4 for the MVP)

- Share of population age 65+ (2020 Census, DS-09)
- Share of people living alone age 65+ (2020 Census, DS-09)
- Share below poverty line (ACS, DS-02)
- Share of households without a vehicle (ACS, DS-02)

## Census data access: bulk files, not the API (DS-02, DS-09; risk R25)

Decided 2026-11-20 (Week 1): download Census data as **bulk files** (ACS table-based summary files,
DHC data files, TIGER/Line zips), not through the Census Data API.

- The API now requires a key in every request URL, which would bring a secret into the workflow
  (R14). Bulk files need no key.
- Bulk files are fixed per release, so downloads are reproducible and can be re-fetched by URL.
- The dashboard never calls the API either way; it reads engine exports only (NFR-09).
- If the API is ever used, keep the key in `.env` only, and show the notice required by the
  [API Terms of Service](https://www.census.gov/data/developers/about/terms-of-service.html):
  "This product uses the Census Bureau Data API but is not endorsed or certified by the Census Bureau."

## Heat resolution vs block size (DS-03, DS-10; risk R27)

Population-weighted heat (ADR 0003) needs a mean LST for each 2020 block. Landsat thermal is
captured at **100 m** and delivered resampled to **30 m** pixels, so 30 m pixels are not independent
measurements.

- Illustration: a 100 m × 200 m urban block covers about 22 pixels at 30 m, but only about 2
  native 100 m thermal footprints. Smaller blocks may contain no pixel center at all.
- A block mean LST is therefore smoother than the pixel count suggests, and neighbouring small
  blocks will often share nearly the same value.
- A block with no valid pixel has a **missing** LST (never 0) and is flagged.
- The per-block method (e.g. pixel-center vs area-fraction weighting) is decided in the Week 9
  methodology and tested in Week 10. Until then, this is a known limitation, not a design choice.

## Candidates scouted in Week 5 (not registered for use yet)

Scouted 2026-12-28 from documentation and catalogue metadata; no downloads. Add row above before using these. Landsat (DS-03) stays the v1 heat source.

| Candidate | Decision | Why |
|---|---|---|
| [CAL FIRE / USFS urban tree canopy](https://www.arcgis.com/home/item.html?id=52e96118f7f74d378beea84541ee1922), 2022, 0.6 m | Use in v1 | CC0 (stated in the USFS viewer). 2020 urban areas only: 99.1% of LA County residents, 34% of land. Outside those urban areas, canopy is missing, never 0; NLCD (DS-04) is the full-county fallback. File format and accuracy unverified |
| [ECOSTRESS LST](https://doi.org/10.5067/ECOSTRESS/ECO_L2T_LSTE.003), 70 m (native ~38 x 69 m) | Backlog | Captured at any hour of day, so scenes are hard to average; needs Earthdata Login and geolocation screening |
| [MASTER airborne LST](https://doi.org/10.3334/ORNLDAAC/2489), ~5-50 m | Backlog | Up to ~99% of blocks in one day, but in strips flown over 4-6 hours; needs gridding |
| [LA County tree canopy 2023](https://www.arcgis.com/home/item.html?id=3a8958e5c4604534b509d4e371cbf548), 1 m | Backlog | Urban/suburban only; reuse terms and bulk download unverified |
| [Meta/WRI canopy height v2](https://registry.opendata.aws/dataforgood-fb-forestsv2/), ~1 m | Backlog | CC BY 4.0; needs a tree-height cutoff; mixed image dates |
| [NAIP imagery](https://registry.opendata.aws/naip/), 0.6 m, 2022 and 2024 | Backlog | Public domain, full county; NDVI also counts grass, and the CAL FIRE layer already derives from this dataset |
| [GHCN-Daily stations](https://www.ncei.noaa.gov/pub/data/ghcn/daily/) | Backlog | Air temperature, ~30 stations in the county bounding box; scene context, not LST verification | 
| HyTES airborne LST | Drop | ~20% of blocks on its best day |
| EPA EnviroAtlas land cover, 1 m | Drop | 2014-2016 sources; 61.1% strict accuracy |
| GSOD stations | Drop | No 2026 data; LAX file ends 2025-08-27 |

## Living Atlas / ArcGIS Online candidates

Scouted 2026-12-28 to 2026-12-30 from item pages, service metadata and small server-side queries; no downloads. None is used in v1. Add a row above before using any of these. Esri's Landsat Level-2, Esri's NLCD canopy and CDC SVI items were skipped as copies of DS-03, DS-04 and DS-05.

| Candidate | Decision | Why |
|---|---|---|
| [NOAA C-CAP canopy](https://www.arcgis.com/home/item.html?id=cf585c300b06462ebfbfbd555be36abe), 2021, 1 m | Backlog | Probably full county; separates trees from shrubs. Terms bar machine learning use for five years from creation without Ecopia Tech Corporation's written consent; ask for consent before any M5 use. Rights to publish derived values and California creation date unverified; NOAA did no accuracy assessment |
| [NOAA / CAPA Heat Watch air temperature](https://www.arcgis.com/home/item.html?id=a65b70804bf64db5ae18cbbbd5eee2b1), 2019-09-15, 30 m | Backlog (DS-07 candidate) | CC0. Footprints hold at most ~54% of residents, so not usable for H. Modelled from car readings and Sentinel-2, so not fully independent of canopy. The [original OSF release](https://osf.io/tdsy7/) has no license set |
| [Census CRE for Heat](https://www.census.gov/data/experimental-data-products/cre-heat.html), 2022, tract | Backlog | Free to use with credit to the U.S. Census Bureau. Possible comparison for V; experimental, noisy at tract level, and components cannot be separated |
| [Trust for Public Land heat anomalies](https://www.arcgis.com/home/item.html?id=5ba6737217704d279356d0feca290bf2), 2025, 30 m | Drop | Derived from Landsat like DS-03, but relative to each city's own mean, so not comparable countywide; cities only |
| [FEMA Community Resilience Challenges Index](https://www.arcgis.com/home/item.html?id=4e43295b0f1f404aac2c0c1115d44293), tract | Drop | General disaster index of 22 indicators; coarser than DS-02/DS-09 and overlaps them; no margins of error |

## Rules

- Raw downloads go in `data/raw/` (git-ignored). Clipped samples go in `data/sample/`.
- Record download date and exact URL/query in the Notes column.
- Boundary vintage and ACS vintage must use the same tract and block-group definitions (2020-based
  geography for ACS 2020+), so block-group codes match the 2020 block `GEOID20` prefixes.
