# 3D-SR1

**Langues :** [English](README.md) · [Français](README.fr.md)

Plugin Autodesk Maya pour la **cinématographie stéréoscopique (S-3D)**.

Développé en **2010** par **Erwan Devigon** et **SARL Supamonks**, 3D-SR1 est un outil de cinématographie « True Stereo-3D » publié ici sous sa forme de plugin Autodesk Maya (Windows et Linux, 32 et 64 bits).

> **Ce qu’est ce dépôt.** Une **archive source historique** d’un plugin Maya **commercial**, publiée **tel qu’il était livré fin 2011** — pipeline, outillage, serveur de licence, chiffrement des scripts, le tout. Ce n’est **pas** un produit open source clé en main moderne, et il est **peu probable** qu’il compile ou tourne sur un Maya actuel sans un vrai travail de portage. La licence MIT ouvre la réutilisation légale; ramener le code dans une stack libre contemporaine revient à qui s’en saisit.

## Licence

Le code et la documentation **originaux 3D-SR1** (hors composants tiers, voir ci-dessous) sont publiés ici sous licence **[MIT](LICENSE)** :

```text
Copyright (c) 2009-2026 Erwan Devigon
```

Toute réutilisation d’une copie ou d’une portion substantielle doit **conserver cette notice de copyright et le texte de la licence MIT** — c’est la condition d’attribution prévue par MIT.

**Serveur de licence & chiffrement (historique, as-was — unused under MIT).**  
Le démon de licence Jetty et les outils `__ADMIN__` sont conservés parce qu’ils faisaient partie de l’**architecture produit commerciale**. Sous cette publication MIT, ils sont **archivés** : plus rien ici n’exige d’acheter ou de valider une licence. Un fork peut les retirer, les court-circuiter ou les remplacer à sa guise.

### Composants tiers (non couverts par cette licence MIT)

Ce dépôt peut encore contenir des éléments dont vous n’êtes pas libre de changer la licence :

| Composant | Emplacement typique | Remarque |
|-----------|---------------------|----------|
| Autodesk Maya DevKit (headers / libs) | `__PLUGIN__/04_COMPILATION/_INPUTS_/INCLUDE/20xx_*` | Propriété Autodesk — à ne pas redistribuer sans droit ; préférez un DevKit obtenu auprès d’Autodesk |
| wxWidgets 2.8.x | `INCLUDE/wx_vs8`, `INCLUDE/wx_vs9` | Licence wxWindows / LGPL-like — voir les notices wxWidgets |
| Jetty **7.1.5**, servlet-api **2.5**, JDK **6**, ProGuard **4.5.x**, JavaService | `dist/lib/` du serveur de licence, `JAVASERVICE/` | **Non livrés** — à se procurer séparément ; chaque binaire a sa propre licence |

Maya® est une marque d’Autodesk, Inc. Ce projet n’est pas affilié à Autodesk.

---

## À propos

D’après le [manuel utilisateur](docs/user-manual.pdf) :

> *3D-SR1 est un puissant plug-in logiciel de stéréoscopie (S-3D) compatible avec Autodesk Maya. 3D-SR1 rend facile et rapide une production haute qualité en prise de vue stéréoscopique S-3D.*

Le plugin crée un **rig stéréo** à trois caméras :

| Caméra | Rôle |
|--------|------|
| Œil gauche | Image pour l’œil gauche |
| Centrale | Référent « classique » (cadrage, focale, animation, etc.) |
| Œil droit | Image pour l’œil droit |

Trois plans définissent le volume scénique : **Convergence**, **Far**, **Near**. L’interface (basée sur **wxWidgets**) pilote ces paramètres ; le cœur de calcul vit dans le nœud Maya `st3DSR1Node`.

Documentation d’origine livrée avec ce dépôt :

| Document | Contenu |
|----------|---------|
| [`docs/user-manual.pdf`](docs/user-manual.pdf) | Concepts S-3D, rig, interface Shelf, modes Easy / Expert, plans Near/Far/Convergence |
| [`docs/server-manual.pdf`](docs/server-manual.pdf) | Installation et configuration du **serveur de licence**, plugin et bundle |
| [`docs/compile-windows.pdf`](docs/compile-windows.pdf) | Mode opératoire de build Windows (époque Supamonks) |
| [`docs/licence-creator.pdf`](docs/licence-creator.pdf) | Notes sur l’outil de création de licences |

Le packaging installer conserve des **copies** sous `__PLUGIN__/05_INSTALLER/WINDOWS/_INPUTS_/MANUALS/` (chemins NSIS `file`).

---

## Contenu du dépôt

```
├── LICENSE                   ← licence MIT (Erwan Devigon)
├── README.md                 ← English (default on GitHub)
├── README.fr.md              ← Français
├── docs/                     ← manuels & mode opératoire (canonique)
│   ├── user-manual.pdf
│   ├── server-manual.pdf
│   ├── compile-windows.pdf
│   └── licence-creator.pdf
├── __PLUGIN__/               ← pipeline de production du plugin
│   ├── 01_IMAGES/            ← icônes UI → stimgfarm.cpp
│   ├── 02_SCRIPT_PYTHON/     ← scripts Maya (rig, shelf, caméras…)
│   ├── 03_ENCRYPTAGE_PYTHON/ ← embarquement chiffré des scripts (Java + transform.py)
│   ├── 03_ENCRYPTAGE_PYTHON_LINUX/
│   ├── 04_COMPILATION/       ← sources C++ Windows (+ DevKit/wx locaux, hors git)
│   ├── 04_COMPILATION_LINUX/ ← port Linux (NetBeans)
│   └── 05_INSTALLER/         ← scripts NSIS / setup + sources serveur de licence
│       └── …/MANUALS/        ← copies de docs/ pour packaging NSIS
└── __ADMIN__/                ← outils internes licence (RSAKeyGen, SupaLicense)
```

**Publication sources only :** les binaires rebuildables (`.mll`, `.so`, `.exe`, `.jar`, `.war`, …) et dépôts externes (Jetty, ProGuard, JDK, …) **ne sont pas** dans git — les dossiers `_OUTPUTS_/` / `dist/` / `lib/` restent comme cibles de build vides.

---

## Architecture technique (rappel)

- **Windows** : plugin Maya monolithe (`.mll`) — UI wxWidgets + logique Maya dans le même module.
- **Linux** : séparation en deux projets NetBeans :
  - `st3DSR1Lib` → `st3DSR1_*.so` (plugin Maya)
  - `st3DSR1exe` → exécutable UI communiquant avec Maya (`stMayaCom`, etc.)
- **Scripts Python** : développés dans `02_SCRIPT_PYTHON/`, puis **chiffrés** et embarqués dans `stpythoncode.cpp` via l’outil Java `Transform` (ou `transform.py`).
- **Serveur de licence** (protection commerciale d’époque) : Java embarqué (Jetty 7.1.5), ports **8563** (plugin ↔ serveur) et **3636** (admin web) ; outils admin dans `__ADMIN__/`. **Historical as-was ; unused under MIT** (voir [Licence](#licence)).

---

## Dépendances et SDK

### Commun

| Dépendance | Version / notes (d’après l’archive) |
|------------|-------------------------------------|
| **Autodesk Maya DevKit** | Headers & libs pour Maya **2009 / 2010 / 2011**, 32 et 64 bits (`OpenMaya`, `Foundation`, …). Des copies d’époque sont dans `__PLUGIN__/04_COMPILATION/_INPUTS_/INCLUDE/{2009,2010,2011}_{32,64}/`. |
| **wxWidgets** | **2.8.11** (`wx_vs8` / `wx_vs9` dans `INCLUDE/`). Libs liées : `wxmsw28u_core`, `wxbase28u`, `wxbase28u_net` (Windows) ; `wx-config` (Linux). |
| **Boost** | Au minimum `boost::thread` (mutex / condition) — typiquement fourni via l’environnement Maya / Boost de l’époque. |
| **Java** | **JDK 6** (arbres d’époque : `jdk1.6.0_21` sous `JAVASERVICE/` — **hors git**). Outil d’encryptage + serveur de licence. |
| **Jetty 7.1.5** + **servlet-api 2.5** | Déposer les jars d’époque dans `LocalServerEmbedded/dist/lib/` (et `server/data/lib/` sous Linux). |
| **ProGuard 4.5.x** | Durcissement optionnel après le build du jar serveur (`proguard.bat` / `proguard.pro`). |
| **Python** | Scripts Maya **2.x** (Maya 2009–2011). |

### Windows

| Outil | Usage |
|-------|--------|
| **Visual C++ 2005 (VC8)** | Build Maya **2009** → `st3DSR1_maya2009.sln` / `.vcproj` |
| **Visual C++ 2008 (VC9)** | Build Maya **2010 & 2011** → `st3DSR1_maya2011.sln` / `.vcproj` |
| **NSIS** (« Venis IX » dans le mode opératoire d’origine) | Génération des `install_3D-SR1_*.exe` à partir des scripts `.nsi` |
| Libs système | `comctl32`, `rpcrt4`, `ws2_32`, runtime MSVC (`msvcr71.dll` fourni à côté des installers) |

### Linux

| Outil | Usage |
|-------|--------|
| **NetBeans** + toolchain **GNU g++** | Projets `st3DSR1Lib` et `st3DSR1exe` |
| Maya installée | Chemins d’époque du type `/usr/autodesk/maya2011-x64/{include,lib}` |
| **wxWidgets** système | Flags via `wx-config --cxxflags` / `--libs` |

> **Note redistribution.** DevKit Maya / wxWidgets (`INCLUDE/`), JDK, Jetty, servlet-api, ProGuard et autres dépôts externes sont **exclus de git** (voir `.gitignore`) : à se procurer séparément pour recompiler. Vérifiez les conditions de chaque éditeur avant toute redistribution locale.

---

## Compilation

Le pipeline historique (Windows) est décrit en détail dans le [mode opératoire de compilation](docs/compile-windows.pdf). Résumé :

### 1. Images UI → `stimgfarm.cpp`

```text
01_IMAGES/
  transform_pic.py / transform_pic__.bat
  _INPUT_/ICONS-3DSR1/  →  _OUTPUT_/ + copie vers 04_COMPILATION/_INPUTS_/stimgfarm.cpp
```

Les chemins d’entrée / sortie sont dans `transform_pic__.bat` (et le script Python) : à mettre à jour si l’arborescence bouge.

### 2. Scripts Python → `stpythoncode.cpp`

Scripts historiquement embarqués (versions incrémentées à la racine de `02_SCRIPT_PYTHON/`) : `Create_Delete_3DSR1rig-…`, `stereo_rig-…`, `Create_Shelf-…`.

1. Éditer / versionner les scripts dans `02_SCRIPT_PYTHON/` (travail dans le sous-dossier, puis copie versionnée à la racine).
2. Mettre à jour les noms de fichiers dans le projet Java  
   `03_ENCRYPTAGE_PYTHON/_INPUTS_/Transform/` (NetBeans) — notamment dans `transform/src/transform/Main.java` —  
   ou utiliser `03_ENCRYPTAGE_PYTHON/transform.py`.
3. Générer `stpythoncode.cpp` puis le placer dans `04_COMPILATION/_INPUTS_/`.

Équivalent Linux : `03_ENCRYPTAGE_PYTHON_LINUX/`. Attention sous NetBeans : le projet compilé par défaut est celui **en gras** dans la liste — sélectionner bien `Transform`.

### 3. Plugin C++

**Windows**

1. Ouvrir la solution adaptée :
   - Maya 2009 → Visual **2005** + `04_COMPILATION/st3DSR1_maya2009.vcproj`
   - Maya 2010 / 2011 → Visual **2008** + `04_COMPILATION/st3DSR1_maya2011.vcproj`
2. Les chemins `AdditionalIncludeDirectories` / `AdditionalLibraryDirectories` / sorties sont relatifs au dossier `04_COMPILATION/` (et non plus `S:\01_PROJETS\...`).
3. Compiler en **Release** pour chaque configuration Maya × arch (6 binaires `.mll`).
4. Sorties : `04_COMPILATION/_OUTPUTS_/maya_20XX/st3DSR1_20XX_32|64.mll`

Fichiers cœur souvent retouchés à l’époque : `st3dsr1compute.*` (calcul), `stuiframe.*` (UI wx).

**Tip test rapide :** en boucle compile/test, propriétés du projet → Linker : sortir un `st3DSR1.mll` (sans suffixe version) directement dans un dossier vu par Maya (Plugin Manager). Remettre le nom versionné avant une livraison.

**Linux**

1. Installer Maya 2009/2010/2011 + DevKit, wxWidgets, NetBeans.
2. Ouvrir :
   - `04_COMPILATION_LINUX/_INPUTS_/NetBeanProjects/st3DSR1Lib`
   - `04_COMPILATION_LINUX/_INPUTS_/NetBeanProjects/st3DSR1exe`
3. Ajuster les chemins Maya (`-I…/include`, `-L…/lib`) et `wx-config`.
4. Build Release → `.so` + exécutable UI.

### 4. Installateurs

- **Windows** : compiler les scripts NSIS sous `05_INSTALLER/WINDOWS/_WORK_/` → sorties dans `_OUTPUTS_/`.
- **Linux** : paquets / `setup.sh` sous `05_INSTALLER/LINUX/`.

### 5. Serveur de licence (archival)

Conservé en **sources** pour la stack commerciale as-was (voir [Licence](#licence)). Rebuild local :

1. Se procurer **JDK 6**, jars **Jetty 7.1.5** + **servlet-api 2.5** → les placer sous `LocalServerEmbedded/dist/lib/` (miroir sous Linux `server/data/lib/` si besoin).
2. Compiler le projet NetBeans `05_INSTALLER/WINDOWS/_INPUTS_/LocalServerEmbedded/` → `dist/LocalServerEmbedded.jar`.
3. Durcissement optionnel d’époque : installer **ProGuard 4.5.x** à côté du projet et lancer `proguard.bat` → `LocalServerEmbedded_out.jar` (celui que NSIS emballe).
4. Outils admin : `__ADMIN__/SupaLicense`, `__ADMIN__/RSAKeyGen` (sources only ; rebuild du WAR en local).
5. Procédure utilisateur d’époque : [manuel serveur](docs/server-manual.pdf) (ère Java 6, ports 3636 / 8563)

---

## Installation & usage (époque)

Voir les manuels PDF. En bref (manuel serveur) :

1. Installer le **serveur de licence** (`install_3D-SR1_LICENSE_SERVER.exe` ou équivalent Linux) — **Java** nécessaire.
2. Configurer via l’UI admin (`http://localhost:3636`), échanger l’adresse MAC contre un code licence.
3. Installer le **plugin** (`install_3D-SR1_PLUGIN.exe`) ou le **bundle** portable.
4. Dans Maya : charger le plugin, utiliser le Shelf **3D-SR1** pour créer/détruire des rigs et régler les paramètres stéréo.

Le détail des modes Easy / Expert, Near/Far planes, etc. est dans le [User Manual](docs/user-manual.pdf).

---

## Pour qui voudrait reprendre le flambeau

Cet arbre est du **matériel historique pré-mâché**, pas un produit maintenu. En cas de fork, le travail typique inclut : retirer ou stubber le serveur de licence et/ou le chiffrement, retargeter un SDK Maya (ou autre DCC) actuel, remplacer wxWidgets 2.8 / Python 2 / VS 2005–2008. Rien de tout cela n’est fait ici volontairement — l’intérêt de la publication, c’est la **structure d’époque**, intacte.

---

## Crédits

- **Erwan Devigon** — conception, développement, PI ; publication d’archive sous MIT
- **SARL Supamonks** — contexte de développement commercial d’origine (2009–2011)
- Manuels d’époque sous [`docs/`](docs/)
