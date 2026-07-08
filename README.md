# nvapi-cmd

`nvapi-cmd` is a lightweight command-line utility for managing, monitoring, and overclocking NVIDIA GPUs on Windows. It interfaces directly with the NVIDIA NVAPI library to apply clock/voltage settings without requiring heavy GUI tools (like [MSI Afterburner](https://www.msi.com/Landing/afterburner/graphics-cards)).

This project is a customized fork of [nvapioc](https://github.com/Demion/nvapioc) with the following changes:
* **NVIDIA Optimized**: Removed all legacy AMD/ATI-related commands and libraries to keep the utility focused purely on NVIDIA GPUs.
* **Custom Voltage/Frequency Curves**: Added capability to save (`-curve 1 -1`), load, and apply (`-curve 1 1`) custom voltage/frequency tables from standard CSV files for undervolting and custom frequency locks.
* **Automation Ready**: Bundled batch shortcuts and a silent Task Scheduler logon installer for applying overclock profiles automatically on startup.


## Build or Download

### Download Pre-compiled Release
If you just want to use the pre-compiled tool:
1. Go to the **Releases** section on the GitHub repository.
2. Download the latest `nvapi-cmd.zip` release package.
3. Extract the contents to your chosen directory.

### Compiling from Source
If you are compiling locally or modifying the source:
1. Run `build.bat` on Windows.
2. The compiled binary, shortcuts, and logon scripts will be output to the `release/` directory.


## Installation

### Running at Logon (Automatic Startup)
To automatically apply your overclocking parameters and custom curves when you log in:
1. Run `shortcuts\run_nvapicmd_install_logon_task.bat` as Administrator.
2. This creates a silent, elevated Scheduled Task (`Custom\NvapiCmd-LogOn-Run`) that triggers 30 seconds after you log on.
3. Edit `logon_profile.bat` in the root folder to customize the power limits, core/memory offsets, and curve loads applied on startup.

> [!IMPORTANT]
> Choose the final directory location for `nvapi-cmd` **before** running the installation task. The Scheduled Task registers the absolute path of the shortcuts and logon profile, so moving or renaming the files after installation will break the logon task.


## Usage

### Shortcuts

The `shortcuts/` directory contains helper batch files that automatically request administrator elevation via UAC when executed:
* **`run_nvapicmd_dump_curve.bat`**: Creates the `curves/` directory, dumps the current active GPU clock/voltage curve into `curves/current.csv`, and sets up `curves/default.csv` as your baseline profile if it doesn't already exist.
* **`run_nvapicmd_load_curve.bat`**: Loads and applies the voltage/frequency curve defined in `curves/default.csv`.
* **`run_nvapicmd_power_limit.bat`**: Sets a custom GPU power limit (defaults to 100%).


### Command Line

```bash
nvapi-cmd.exe [options]
```

### Options

| Command | Syntax | Description |
|---------|--------|-------------|
| `-core` | `gpuBusId pState frequencyKHz` | Set core clock offset (0 = default) |
| `-mem` | `gpuBusId pState frequencyKHz` | Set memory clock offset (0 = default) |
| `-cvolt` | `gpuBusId pState voltageUV` | Set core voltage (0 = default) |
| `-mvolt` | `gpuBusId pState voltageUV` | Set memory voltage (0 = default) |
| `-power` | `gpuBusId power` | Set power limit offset |
| `-temp` | `gpuBusId priority tempC` | Set temperature target (priority: 0/1) |
| `-fan` | `gpuBusId fanIndex speed` | Set fan speed (-1 = auto) |
| `-led` | `gpuBusId type brightness` | Control LEDs (type: 0=logo, 1=SLI bridge) |
| `-curve` | `gpuBusId operation [filename.csv]` | Define voltage/frequency curve (operation: 0 = reset; -1 = save to csv; 1 = load from csv; filename required for -1 and 1) |
| `-log` | `enable` | Toggle logging (0=off, 1=on) |
| `-restart` | | Restart GPU driver |


### Examples

Below are some examples of how to make use of `nvapi-cmd` commands:

- Set power limit for GPU ID 1 to 85%:

```bash
nvapi-cmd -power 1 85
```

- Set core clock offset for GPU ID 1 and performance state 0 (P0) to +300Mhz:

```bash
nvapi-cmd -core 1 0 300000
```

- Set memory clock offset for GPU ID 1 and performance state 0 (P0) to +3000Mhz:

```bash
nvapi-cmd -mem 1 0 3000000
```

- Reset voltage/frequency curve (to default values) for GPU ID 1:

```bash
nvapi-cmd -curve 1 0
```

- Save voltage/frequency curve for GPU ID 1 to 'curve.csv':

```bash
nvapi-cmd -curve 1 -1 curve.csv
```

- Load and set voltage/frequency curve for GPU ID 1 from 'curve.csv':

```bash
nvapi-cmd -curve 1 1 curve.csv
```

- Example voltage/frequency curve file (`curve.csv`):

```csv
voltageUV,frequencyKHz
450000,210000
460000,210000
465000,210000
470000,210000
475000,210000
485000,255000
490000,300000
495000,330000
500000,375000
```r 1 85
```

- Set core clock offset for GPU ID 1 and performance state 0 (P0) to +300Mhz:

```bash
nvapi-cmd -core 1 0 300000
```

- Set memory clock offset for GPU ID 1 and performance state 0 (P0) to +3000Mhz:

```bash
nvapi-cmd -mem 1 0 3000000
```

- Reset voltage/frequency curve (to default values) for GPU ID 1:

```bash
nvapi-cmd -curve 1 0
```

- Save voltage/frequency curve for GPU ID 1 to 'curve.csv':

```bash
nvapi-cmd -curve 1 -1 curve.csv
```

- Load and set voltage/frequency curve for GPU ID 1 from 'curve.csv':

```bash
nvapi-cmd -curve 1 1 curve.csv
```

- Example voltage/frequency curve file (`curve.csv`):

```csv
voltageUV,frequencyKHz
450000,210000
460000,210000
465000,210000
470000,210000
475000,210000
485000,255000
490000,300000
495000,330000
500000,375000
```