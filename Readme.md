# ⚡ RP2040 Bare-Metal Bringup — From Zero to Blinking LED

> Système embarqué bare-metal complet sur Raspberry Pi Pico (RP2040).  
> Zéro SDK, zéro librairie externe — juste du C, un linker script, et les registres.

---

## 🧠 Ce que ce projet démontre

La question que personne ne pose :

> **"Que se passe-t-il entre le moment où tu branches l'alimentation et le moment où `main()` s'exécute ?"**

Ce projet y répond complètement — en écrivant chaque couche from scratch.

---

## 📐 Architecture

```
rp2040_baremetal/
├── boot2.S        ← Stage 2 bootloader (checksummé, 256 bytes)
├── startup.c      ← Code exécuté AVANT main()
├── main.c         ← Programme (blink LED GPIO25)
├── rp2040.ld      ← Linker script (carte mémoire complète)
├── CMakeLists.txt ← Build system (arm-none-eabi-gcc)
├── uf2conv.py     ← Convertisseur .bin → .uf2
└── uf2families.json
```

---

## 🔄 Séquence de démarrage complète

```
1. Alimentation
        ↓
2. BootROM (gravé en usine par Raspberry Pi)
   → vérifie CRC32 des 256 premiers bytes de Flash
        ↓
3. boot2.S (0x10000000)
   → configure la Flash XIP en mode QSPI rapide
        ↓
4. Vector Table (0x10000100)
   → CPU lit _stack_top → initialise Stack Pointer
   → CPU lit reset_handler → saute au startup
        ↓
5. startup.c — reset_handler()
   → copie .data de Flash vers SRAM
   → zero-initialise .bss
        ↓
6. main()
   → unreset IO_BANK0
   → configure GPIO25
   → blink !
```

---

## 🗺️ Carte mémoire RP2040

```
0x00000000 → BootROM      (32KB)  — Raspberry Pi, read-only
0x10000000 → Flash XIP    (2MB)   — TON code
0x20000000 → SRAM         (264KB) — tes variables + stack
```

### Linker script

```ld
MEMORY {
    SRAM  (rwx) : ORIGIN = 0x20000000, LENGTH = 264K
    FLASH (rx)  : ORIGIN = 0x10000000, LENGTH = 2M
}

SECTIONS {
    .boot2  → Flash (256 bytes, en tout premier)
    .text   → Flash (vector table + code)
    .data   → Flash (stockage) / SRAM (exécution)
    .bss    → SRAM  (zero-initialisé par startup)
}
```

---

## ⚙️ Startup code

```c
void reset_handler(void) {
    // 1. Copier .data de Flash → SRAM
    uint32_t *src = &_data_flash;
    uint32_t *dst = &_data_start;
    while (dst != &_data_end) {
        *dst++ = *src++;
    }

    // 2. Zero-initialiser .bss
    dst = &_bss_start;
    while (dst != &_bss_end) {
        *dst++ = 0;
    }

    // 3. Lancer le programme
    main();
}
```

---

## 🔌 Registres GPIO utilisés

| Registre | Adresse | Rôle |
|----------|---------|------|
| IO_BANK0 GPIO25_CTRL | 0x400140CC | Sélection fonction SIO |
| SIO GPIO_OE_SET | 0xD0000024 | Active la sortie GPIO25 |
| SIO GPIO_OUT_SET | 0xD0000014 | Met GPIO25 à HIGH |
| SIO GPIO_OUT_CLR | 0xD0000018 | Met GPIO25 à LOW |
| RESETS | 0x4000C000 | Unreset IO_BANK0 |

---

## 🚀 Build et Flash

### Prérequis

```bash
sudo apt install cmake gcc-arm-none-eabi python3
```

### Générer le boot2

```bash
git clone https://github.com/raspberrypi/pico-sdk
cd pico-sdk && git submodule update --init
mkdir build && cd build
cmake .. -DPICO_BOARD=pico -DPICOTOOL_FORCE_FETCH_FROM_GIT=1
make bs2_default_bin
python3 ../src/rp2040/boot_stage2/pad_checksum \
    -s 0xffffffff \
    ./src/rp2040/boot_stage2/bs2_default.bin \
    /path/to/project/boot2.S
```

### Compiler

```bash
mkdir build && cd build
cmake ..
make
```

### Flasher

1. Maintenir **BOOTSEL** sur la Pico
2. Brancher le câble USB
3. Relâcher BOOTSEL — la Pico apparaît comme `RPI-RP2`
4. Le `.uf2` est copié automatiquement

---

## 📊 Empreinte mémoire

| Métrique | Valeur |
|----------|--------|
| Taille totale | **1024 bytes** |
| Boot2 | 256 bytes |
| Code + Vector Table | ~768 bytes |
| SDK utilisé | **0** |
| Librairies externes | **0** |

---

## 🧠 Concepts implémentés

- **Linker script** — carte mémoire complète, sections LMA/VMA
- **Vector Table ARM Cortex-M** — pointeurs d'interruption
- **Startup code** — initialisation mémoire avant main()
- **Boot2 stage** — configuration Flash XIP + CRC32
- **Memory-mapped registers** — accès GPIO direct
- **Bare-metal bringup** — zéro abstraction, zéro OS

---

## 👤 Auteur

**Ferdinand** — Étudiant en électronique embarquée, ENSET Lokossa, Bénin  
GitHub : [@Ferdinaelectro1](https://github.com/Ferdinaelectro1)

---

## 📄 Licence

MIT License — libre d'utilisation et de modification.