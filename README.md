# Expert System Workbench (SDL2 Graphical C)

An interactive, graphical **2D Expert System Workbench** implemented in pure C and SDL2. This project was developed as a modular application for the **LO21 course (Data Structures and Algorithms)** at the **University of Technology of Belfort-Montbéliard (UTBM)**.

It features a custom **Cyber-Industrial Graphite & Amber** design with cybernetic corner panel frames, custom text inputs, and a visual node dependency graph traceback.

---

## 🌟 Key Features

* **Forward Chaining Inference Engine**: Recursively evaluates rules from a Knowledge Base (`BaseConnaissances`) to derive new logical facts.
* **Hash-Map Optimization Cache**: Integrates a custom hash table index lookup to check fact membership in $O(1)$ time, bypassing linear list scans.
* **Visual Dependency Graph**: Builds a GrapheDependances (proof tree) showing how facts lead to other facts. Circular nodes represent facts, and directional arrowheads represent rules.
* **Interactive Proof Trace**: Hovering over a derived fact highlights its entire recursive pedigree path in green, tracing back to the original user-entered facts.
* **Custom Text-Input System**: Implement text boxes inside SDL2 using text-input event hooks to easily add rules and facts dynamically.
* **Distinct Visual Design**: Designed with a deep graphite/charcoal layout, vibrant orange button controls, and custom double-bordered cybernetic panels.

---

## 📂 Architecture and Data Structures

The project is highly modular, splitting concerns into logical abstract datatypes (ADTs):

* `liste_chaine`: A recursive linked-list implementation used to store premise propositions and lists of facts.
* `regle`: Structure defining an expert rule (a list of premise strings and a single conclusion string).
* `base_connaissances`: A linked list of rules representing the rule database.
* `hach`: A bucket-chained hash map used to cache known facts for $O(1)$ lookup times.
* `moteur` & `dependances`: Core forward chaining logic and proof traceback tree nodes.
* `gui`: Core rendering code containing bitmap font drawers, cybernetic panels, circle renderers, and arrow vector mathematics.
* `app`: Core event loop, state machine router, and modal input controllers.

---

## 🚀 Getting Started

### Prerequisites

You need the **CMake** build utility and a **MinGW GCC C compiler** toolchain. The necessary precompiled 64-bit Windows SDL2 DLLs and headers are prepackaged inside the `SDL2-2.30.5` directory of this repository for convenience.

### Compilation

Open a command line in the project folder and run:

```bash
# 1. Create a build directory
mkdir build
cd build

# 2. Configure project makefiles
cmake -G "MinGW Makefiles" ..

# 3. Compile and build the executable
mingw32-make
```

Upon successful compilation, the compiled binary `LO21_A25_1_.exe` will be generated in your `build` directory, and the required `SDL2.dll` library will be automatically copied next to it.

---

## 💡 How to Use

1. **Workbench Panel**:
   - Manage rules and facts inside the left and right panels.
   - Click "Add Rule" or "Add Fact" to input new strings directly.
   - Select any rule or fact and click "Delete" to remove it.
2. **Launch Inference**:
   - Click "Run Inference". The log console will print each deduction step.
3. **Inspect the Graph**:
   - Click "Show Graph". Hover your mouse over the derived Violet nodes to highlight their logical proof chain back to the Blue base facts.
