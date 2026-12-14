# 3D-SR1

**Languages:** [English](README.md) · [Français](README.fr.md)

Autodesk Maya plugin for **stereoscopic (S-3D) cinematography**.

Developed in **2010** by **Erwan Devigon** and **SARL Supamonks**, 3D-SR1 is a “True Stereo-3D” cinematography tool published here in its Autodesk Maya plugin form (Windows and Linux, 32- and 64-bit).

> **What this repository is.** A **historical source archive** of a **commercial** Maya plugin, published **as it stood in its late 2011 shipping form** — pipeline, tooling, license server, script encryption and all. It is **not** a turnkey modern open-source product and is **unlikely to build or run** on current Maya without serious porting work. The MIT license unlocks reuse; bringing the code into a contemporary free stack is left to whoever picks it up.

## License

Original **3D-SR1** code and documentation (excluding third-party components; see below) are released here under the **[MIT](LICENSE)** license:

```text
Copyright (c) 2009-2026 Erwan Devigon
```

Any reuse of a copy or substantial portion must **retain this copyright notice and the MIT license text** — that is MIT’s attribution requirement.

**License server & encryption (historical, as-was — unused under MIT).**  
The Jetty license daemon, `__ADMIN__` tools are kept because they were part of the **commercial product architecture**. Under this MIT release they are **archival**: nothing here still requires buying or validating a license. Forks may strip, bypass, or replace them at will.

### Third-party components (not covered by this MIT license)

This repository may still contain material you are not free to relicense:

| Component | Typical location | Note |
|-----------|------------------|------|
| Autodesk Maya DevKit (headers / libs) | `__PLUGIN__/04_COMPILATION/_INPUTS_/INCLUDE/20xx_*` | Autodesk property — do not redistribute without rights; prefer a DevKit obtained from Autodesk |
| wxWidgets 2.8.x | `INCLUDE/wx_vs8`, `INCLUDE/wx_vs9` | wxWindows / LGPL-like license — see wxWidgets notices |
| Jetty **7.1.5**, servlet-api **2.5**, JDK **6**, ProGuard **4.5.x**, JavaService | license-server `dist/lib/`, `JAVASERVICE/` | **Not shipped** — obtain separately; each has its own license |

Maya® is a trademark of Autodesk, Inc. This project is not affiliated with Autodesk.

---

## About

From the [user manual](docs/user-manual.pdf):

> *3D-SR1 is a powerful stereoscopy (S-3D) software plug-in compatible with Autodesk Maya. 3D-SR1 makes high-quality stereoscopic S-3D production easy and fast.*

The plugin creates a **stereo rig** with three cameras:

| Camera | Role |
|--------|------|
| Left eye | Image for the left eye |
| Center | “Classic” reference (framing, focal length, animation, etc.) |
| Right eye | Image for the right eye |

Three planes define the scenic volume: **Convergence**, **Far**, and **Near**. The UI (built with **wxWidgets**) drives these parameters; the compute core lives in the Maya node `st3DSR1Node`.

Original documentation shipped in this repository:

| Document | Contents |
|----------|----------|
| [`docs/user-manual.pdf`](docs/user-manual.pdf) | S-3D concepts, rig, Shelf UI, Easy / Expert modes, Near/Far/Convergence planes |
| [`docs/server-manual.pdf`](docs/server-manual.pdf) | Installing and configuring the **license server**, plugin, and bundle |
| [`docs/compile-windows.pdf`](docs/compile-windows.pdf) | Windows build procedure (Supamonks-era) |
| [`docs/licence-creator.pdf`](docs/licence-creator.pdf) | License creator tool notes |

Installer packaging keeps **copies** under `__PLUGIN__/05_INSTALLER/WINDOWS/_INPUTS_/MANUALS/` (NSIS `file` paths).

---

## Repository layout

```
├── LICENSE                   ← MIT license (Erwan Devigon)
├── README.md                 ← English (default on GitHub)
├── README.fr.md              ← French
├── docs/                     ← manuals & build procedure (canonical)
│   ├── user-manual.pdf
│   ├── server-manual.pdf
│   ├── compile-windows.pdf
│   └── licence-creator.pdf
├── __PLUGIN__/               ← plugin production pipeline
│   ├── 01_IMAGES/            ← UI icons → stimgfarm.cpp
│   ├── 02_SCRIPT_PYTHON/     ← Maya scripts (rig, shelf, cameras…)
│   ├── 03_ENCRYPTAGE_PYTHON/ ← encrypted script embedding (Java + transform.py)
│   ├── 03_ENCRYPTAGE_PYTHON_LINUX/
│   ├── 04_COMPILATION/       ← Windows C++ sources (+ local DevKit/wx, not in git)
│   ├── 04_COMPILATION_LINUX/ ← Linux port (NetBeans)
│   └── 05_INSTALLER/         ← NSIS/setup scripts + license-server sources
│       └── …/MANUALS/        ← copies of docs/ for NSIS packaging
└── __ADMIN__/                ← internal license tools (RSAKeyGen, SupaLicense)
```

**Source-only publish:** rebuildable binaries (`.mll`, `.so`, `.exe`, `.jar`, `.war`, …) and external drops (Jetty, ProGuard, JDK, …) are **not** in git — empty `_OUTPUTS_/` / `dist/` / `lib/` dirs remain as build targets.

---

## Technical architecture (recap)

- **Windows**: monolithic Maya plugin (`.mll`) — wxWidgets UI and Maya logic in one module.
- **Linux**: split into two NetBeans projects:
  - `st3DSR1Lib` → `st3DSR1_*.so` (Maya plugin)
  - `st3DSR1exe` → UI executable talking to Maya (`stMayaCom`, etc.)
- **Python scripts**: authored under `02_SCRIPT_PYTHON/`, then **encrypted** and embedded into `stpythoncode.cpp` via the Java `Transform` tool (or `transform.py`).
- **License server** (period commercial protection): embedded Java (Jetty 7.1.5), ports **8563** (plugin ↔ server) and **3636** (web admin); admin tools under `__ADMIN__/`. **Historical as-was; unused under MIT** (see [License](#license)).

---

## Dependencies and SDKs

### Common

| Dependency | Version / notes (from this archive) |
|------------|-------------------------------------|
| **Autodesk Maya DevKit** | Headers & libs for Maya **2009 / 2010 / 2011**, 32- and 64-bit (`OpenMaya`, `Foundation`, …). Period copies sit under `__PLUGIN__/04_COMPILATION/_INPUTS_/INCLUDE/{2009,2010,2011}_{32,64}/`. |
| **wxWidgets** | **2.8.11** (`wx_vs8` / `wx_vs9` in `INCLUDE/`). Linked libs: `wxmsw28u_core`, `wxbase28u`, `wxbase28u_net` (Windows); `wx-config` (Linux). |
| **Boost** | At least `boost::thread` (mutex / condition) — typically from the Maya environment / Boost of that era. |
| **Java** | **JDK 6** (period trees used `jdk1.6.0_21` under `JAVASERVICE/` — **not in git**). Encrypt tool + license server. |
| **Jetty 7.1.5** + **servlet-api 2.5** | Drop the period jars into `LocalServerEmbedded/dist/lib/` (and Linux `server/data/lib/`). |
| **ProGuard 4.5.x** | Optional hardening after the license-server jar build (`proguard.bat` / `proguard.pro`). |
| **Python** | Maya **2.x** scripts (Maya 2009–2011). |

### Windows

| Tool | Usage |
|------|--------|
| **Visual C++ 2005 (VC8)** | Build Maya **2009** → `st3DSR1_maya2009.sln` / `.vcproj` |
| **Visual C++ 2008 (VC9)** | Build Maya **2010 & 2011** → `st3DSR1_maya2011.sln` / `.vcproj` |
| **NSIS** (“Venis IX” in the original procedure) | Builds `install_3D-SR1_*.exe` from `.nsi` scripts |
| System libs | `comctl32`, `rpcrt4`, `ws2_32`, MSVC runtime (`msvcr71.dll` next to the installers) |

### Linux

| Tool | Usage |
|------|--------|
| **NetBeans** + **GNU g++** toolchain | `st3DSR1Lib` and `st3DSR1exe` projects |
| Installed Maya | Period paths such as `/usr/autodesk/maya2011-x64/{include,lib}` |
| System **wxWidgets** | Flags via `wx-config --cxxflags` / `--libs` |

> **Redistribution note.** Maya DevKit / wxWidgets (`INCLUDE/`), JDK, Jetty, servlet-api, ProGuard and other external drops are **excluded from git** (see `.gitignore`): obtain them separately to rebuild. Check each vendor’s terms before any local redistribution.

---

## Building

The historical Windows pipeline is detailed in the [compilation procedure](docs/compile-windows.pdf). Summary:

### 1. UI images → `stimgfarm.cpp`

```text
01_IMAGES/
  transform_pic.py / transform_pic__.bat
  _INPUT_/ICONS-3DSR1/  →  _OUTPUT_/ + copy into 04_COMPILATION/_INPUTS_/stimgfarm.cpp
```

Input/output paths live in `transform_pic__.bat` (and the Python script): update them if you move the tree.

### 2. Python scripts → `stpythoncode.cpp`

Scripts historically embedded (versioned at the root of `02_SCRIPT_PYTHON/`): `Create_Delete_3DSR1rig-…`, `stereo_rig-…`, `Create_Shelf-…`.

1. Edit / version scripts under `02_SCRIPT_PYTHON/` (work in the subfolder, then copy a versioned file to the root).
2. Update input file names in the Java project  
   `03_ENCRYPTAGE_PYTHON/_INPUTS_/Transform/` (NetBeans) — especially in `transform/src/transform/Main.java` —  
   or use `03_ENCRYPTAGE_PYTHON/transform.py`.
3. Generate `stpythoncode.cpp` and place it in `04_COMPILATION/_INPUTS_/`.

Linux equivalent: `03_ENCRYPTAGE_PYTHON_LINUX/`. Under NetBeans, the default build target is the project shown **in bold** — select `Transform` explicitly.

### 3. C++ plugin

**Windows**

1. Open the matching solution:
   - Maya 2009 → Visual **2005** + `04_COMPILATION/st3DSR1_maya2009.vcproj`
   - Maya 2010 / 2011 → Visual **2008** + `04_COMPILATION/st3DSR1_maya2011.vcproj`
2. `AdditionalIncludeDirectories` / `AdditionalLibraryDirectories` / outputs are relative to `04_COMPILATION/` (no more `S:\01_PROJETS\...`).
3. Build **Release** for each Maya × arch configuration (6 `.mll` binaries).
4. Outputs: `04_COMPILATION/_OUTPUTS_/maya_20XX/st3DSR1_20XX_32|64.mll`

Core files often edited at the time: `st3dsr1compute.*` (compute), `stuiframe.*` (wx UI).

**Quick test tip:** for compile/test loops, project Properties → Linker: output a plain `st3DSR1.mll` straight into a folder Maya loads (Plugin Manager). Restore the versioned name before a release build.

**Linux**

1. Install Maya 2009/2010/2011 + DevKit, wxWidgets, NetBeans.
2. Open:
   - `04_COMPILATION_LINUX/_INPUTS_/NetBeanProjects/st3DSR1Lib`
   - `04_COMPILATION_LINUX/_INPUTS_/NetBeanProjects/st3DSR1exe`
3. Adjust Maya paths (`-I…/include`, `-L…/lib`) and `wx-config`.
4. Release build → `.so` + UI executable.

### 4. Installers

- **Windows**: compile NSIS scripts under `05_INSTALLER/WINDOWS/_WORK_/` → outputs in `_OUTPUTS_/`.
- **Linux**: packages / `setup.sh` under `05_INSTALLER/LINUX/`.

### 5. License server (archival)

Kept as **sources** for the as-was commercial stack (see [License](#license)). Rebuild locally:

1. Obtain **JDK 6**, **Jetty 7.1.5** jars + **servlet-api 2.5** → place under `LocalServerEmbedded/dist/lib/` (mirror into Linux `server/data/lib/` if needed).
2. Build NetBeans project `05_INSTALLER/WINDOWS/_INPUTS_/LocalServerEmbedded/` → `dist/LocalServerEmbedded.jar`.
3. Optional period hardening: install **ProGuard 4.5.x** beside the project and run `proguard.bat` → `LocalServerEmbedded_out.jar` (what NSIS packages).
4. Admin tools: `__ADMIN__/SupaLicense`, `__ADMIN__/RSAKeyGen` (sources only; rebuild the WAR locally).
5. Period end-user procedure: [server manual](docs/server-manual.pdf) (Java 6-era, ports 3636 / 8563)

---

## Installation & usage (period)

See the PDF manuals. In short (server manual):

1. Install the **license server** (`install_3D-SR1_LICENSE_SERVER.exe` or Linux equivalent) — **Java** required.
2. Configure via the admin UI (`http://localhost:3636`), exchange the MAC address for a license code.
3. Install the **plugin** (`install_3D-SR1_PLUGIN.exe`) or the portable **bundle**.
4. In Maya: load the plugin, use the **3D-SR1** Shelf to create/destroy rigs and tune stereo parameters.

Easy / Expert modes, Near/Far planes, etc. are covered in the [User Manual](docs/user-manual.pdf).

---

## For people who might revive this

This tree is **pre-chewed historical material**, not a maintained product. If you fork it, typical work includes: drop or stub the license server and/or encryption, retarget a current Maya (or other DCC) SDK, and replace wxWidgets 2.8 / Python 2 / VS 2005–2008. None of that is done here on purpose — the point of the publish is the **period structure**, intact.

---

## Credits

- **Erwan Devigon** — design, development, IP; MIT archive publication
- **SARL Supamonks** — original commercial development context (2009–2011)
- Period manuals under [`docs/`](docs/)
