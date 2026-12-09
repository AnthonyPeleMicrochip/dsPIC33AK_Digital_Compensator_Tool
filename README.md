<div>
<img src="./compensator_tool/_source_docs/microchip-logo2.png" width="200"/>
</div>

<style>
r { color: Red }
o { color: Orange }
g { color: Green }
</style>

<r></r>
This tool can be used from a GUI or from the command line. Click below for the GUI User's Guide:
[Link to GUI User&#39;s Guide](./compensator_tool/FILTER_CONFIG_GUI_DOCUMENTATION.md)

# *dsPIC33A Digital Compensator Tool User's Guide*

**Compensator calculation and library code generator for dsPIC33A 32-bit DSCs, in Q31 fixed-point or 32-bit floating-point format, for nPnZ compensators from 1P1Z up to 6P6Z.**

From the pole and zero frequencies of an analog compensator design, the tool:

- computes the discrete-time (Z-domain) IIR filter coefficients in **Q31** or **float** format, and plots the analog and digital Bode responses;
- generates the ready-to-build **dsPIC33A compensator library** source code for the selected filter type (**1P1Z, 2P2Z, 3P3Z, 4P4Z, 5P5Z or 6P6Z**): C and assembly files for Q31, C files for float.

> [!WARNING]
> **Q31 fractional implementation: dual bit-shift scaling architecture**
>
> The Q31 library uses a **dual bit-shift architecture**: one bit-shift scaler for the A-terms and one for the B-terms. It also supports a normalization bit-shift at the input (pre-scaler) and at the output (post-scaler) of the compensator.
>
> - **A-terms and B-terms bit-shift scaling: managed by the tool, no user action needed.** The tool computes them and writes them to the coefficient header (`<NAME>_A_TERMS_BIT_SHIFT_SCALING`, `<NAME>_B_TERMS_BIT_SHIFT_SCALING`); the generated `<name>.c` loads them into `<name>_post_shift_A` and `<name>_post_shift_B`.
> - **Input normalization bit-shift (pre-scaler): managed by the user.** `<name>_pre_shift` (default `8`) shifts the control error input (control reference − feedback) before the filter computation.
> - **Output normalization bit-shift (post-scaler): managed by the user.** `<name>_post_scaler` (default `0`) shifts the compensator output before clamping.
> - **Set `<name>_pre_shift` and `<name>_post_scaler` yourself, directly in the generated `<name>.c`**, to match your ADC and PWM scaling. "Generate Library Files" overwrites `<name>.c`: re-apply your values after each library regeneration. "Generate Coefficients" only rewrites the coefficient header, so the A-terms and B-terms scalers are updated automatically.

## *Getting Started: Your First Compensator with the GUI (Q31 Example)*

This walk-through builds the 3P3Z Q31 voltage compensator of the DPSK4 buck example project
(`DPSK4_buck_Q31_3P3Z`), from copying the tool into a project to calling the compensator in
the control interrupt.

1. **Copy the tool into your project.** Copy the whole `compensator_tool` folder into the root
   folder of your MPLAB X or VS Code project, next to `main.c`:

   ```text
   DPSK4_buck_Q31_3P3Z/        <- project root (main.c, nbproject/, ...)
   └── compensator_tool/       <- this folder, copied as is
   ```

2. **Install Python and the packages (once per PC).** You need Python 3.10 or newer, with Tkinter
   for the GUI (Tkinter is part of the standard python.org installer). Then run:

   ```bash
   python -m pip install numpy scipy control matplotlib fxpmath
   ```

   > **Warning:** Depending on your organization's IT policy, **Administrator rights may be required** to install Python packages. If the command above fails with a permission error, open a terminal session **with administrator privileges** (e.g. "Run as Administrator" on Windows) and re-run the `pip install` command from there.

3. **Start the GUI** from a terminal opened in the project root (for example the MPLAB X or
   VS Code terminal):

   ```bash
   cd compensator_tool
   python filter_config_gui.py
   ```

   The GUI opens with a default 3P3Z float configuration.
   If you have the DPSK4 example project, its finished configuration is
   `compensator_tool/dpsk4_buck_Q31_vcomp.json`: start the GUI with
   `python filter_config_gui.py dpsk4_buck_Q31_vcomp.json` (or use **Load JSON**) and go
   to step 5.

4. **Enter the configuration.** Type the **Filter Name first**: each change of the name
   regenerates the header and Bode plot file names (`dpsk4_buck_Q31_vcomp` gives
   `Dpsk4_Buck_Q31_Vcomp.h`), so set those two names afterwards. Values of the Q31 example:

   | GUI field | Q31 example value | Notes |
   | :- | :- | :- |
   | Filter Name | `dpsk4_buck_Q31_vcomp` | Prefix of all generated C names. Letters, digits and underscores only. |
   | C Code .h Header File Name | `DPSK4_BUCK_Q31_vcomp_coefficients.h` | Coefficient header. The library `#include`s it with this exact case. |
   | Bode Plot pdf file name | `DPSK4_BUCK_Q31_Compensator_Bode_Plot.pdf` | Always written to `compensator_tool/_output_docs/`. |
   | Header .h File Output Folder | `./..` | Relative to `compensator_tool`, so `./..` is the project root. |
   | Library Files Output Folder | `./..` | Same folder as the header, so the generated `.c` finds it. |
   | Filter Type | `3P3Z` | Selects the library template. |
   | Author, Description | free text | Copied into the header comment block. |
   | Bode Plot Min / Max Freq (10ⁿ) | `0` / `6` | Bode plot from 1 Hz to 1 MHz. |
   | Bode Plot Nb Points | `1000` | Plot resolution only, no effect on coefficients. |
   | Sampling Frequency (Hz) | `250000` | Rate at which the compensator runs. The example PWM is 500 kHz and `main.c` runs the compensator every second ADC interrupt. |
   | Digital Filter Time Delay (s) | `4e-07` | Only used for the "with erosion" phase curves. |
   | ADC Trigger Point Delay (s) | `1e-06` | Only used for the "with erosion" phase curves. |
   | Coefficient Format | `Q31` | |
   | Plant Data File (optional) | `PLANT.txt` | Plant Bode data shipped with the tool; adds the open-loop plots. |
   | Integrator Pole (Hz) | `90` | |
   | Zeros (Hz) | `2551`, `3827` | |
   | Poles (Hz) | `80000`, `170000` | |

   An nPnZ filter needs **n-1 zeros and n-1 poles** in addition to the integrator pole (3P3Z:
   2 zeros, 2 poles). The Generate buttons refuse a configuration that doesn't match the Filter Type.

   With the Q31 example configuration, the GUI looks like this (action buttons at the bottom):

   <img src="./compensator_tool/_source_docs/filter_config_gui_main_window.png" width="900" alt="Filter Configuration Generator GUI with the Q31 example configuration"/>

5. **Click Save Configuration** to keep your settings in a JSON file of your choice. Both
   Generate buttons also save the configuration as `<Filter Name>.json` in `compensator_tool`,
   overwriting a file of that name without asking.

6. **Click Generate Coefficients.** A Bode plot window opens: review it, then close it. The
   output window appears once the script has finished. Files produced:
   - `DPSK4_BUCK_Q31_vcomp_coefficients.h` in the project root (Header .h File Output Folder)
   - `compensator_tool/_output_docs/DPSK4_BUCK_Q31_Compensator_Bode_Plot.pdf`

7. **Click Generate Library Files.** The library files are written to the project root
   (Library Files Output Folder), overwriting existing files without asking:
   `dpsk4_buck_q31_vcomp.c`, `dpsk4_buck_q31_vcomp.h`, `dpsk4_buck_q31_vcomp_asm.s`,
   `npnz32b.h` and `npnz32b.inc`. File names are always lowercase.

8. **Add the files to your project**, as in the example project:
   - Source files: `dpsk4_buck_q31_vcomp.c`, `dpsk4_buck_q31_vcomp_asm.s`
   - Header files: `dpsk4_buck_q31_vcomp.h`, `DPSK4_BUCK_Q31_vcomp_coefficients.h`,
     `npnz32b.h`, `npnz32b.inc` (keep `npnz32b.inc` in the same folder as the `.s` file, which includes it)

9. **Call the compensator from your code.** Excerpt from the example `main.c`:

   ```c
   #include "dpsk4_buck_q31_vcomp.h"

   uint32_t adc_vbuck = 0;   // feedback: ADC result
   uint32_t ref_vbuck = 0;   // reference, same scaling as the ADC result

   void AD5CH0_Int(enum ADC5_CHANNEL channel, uint32_t adcVal)   // ADC interrupt callback
   {
       adc_vbuck = AD5CH0DATA;
       dpsk4_buck_q31_vcomp_Update(&dpsk4_buck_q31_vcomp);       // computes and writes PG1DC
   }

   void CONTROL_Initialize(void)
   {
       dpsk4_buck_q31_vcomp_Initialize(&dpsk4_buck_q31_vcomp);   // loads coefficients, clears histories
       dpsk4_buck_q31_vcomp.Ports.Source.handle = &adc_vbuck;
       dpsk4_buck_q31_vcomp.Ports.Target.handle = &PG1DC;        // duty cycle register
       dpsk4_buck_q31_vcomp.Ports.ControlReference.handle = &ref_vbuck;
       dpsk4_buck_q31_vcomp.Limits.MinOutput = PWM_PG1_DC_MIN;
       dpsk4_buck_q31_vcomp.Limits.MaxOutput = PWM_PG1_DC_MAX;
   }
   ```

   In `main()`, the example configures the DSP engine (`CORCON` fractional, signed and
   saturation bits), calls `CONTROL_Initialize()`, registers the ADC callback, then sets
   `dpsk4_buck_q31_vcomp.Status.bits.Enable = true;`. See `main.c` of the example for the
   complete code.
   - **Don't define** `dpsk4_buck_q31_vcomp_coefficients` or `dpsk4_buck_q31_vcomp_histories`
     in your code: since v2.3 the generated `.c` defines them. A second definition fails the
     link with `multiple definition`.
   - The normalization defaults `dpsk4_buck_q31_vcomp_pre_shift = 8` and
     `dpsk4_buck_q31_vcomp_post_scaler = 0` in the generated `.c` are yours to adapt to your
     ADC and PWM scaling.

10. **Build the project.** When you later move poles or zeros only, **Generate Coefficients**
    is enough: the library `.c` includes the coefficient header, so a rebuild picks up the new
    values. Run **Generate Library Files** again only when the Filter Name, Filter Type or
    Coefficient Format changes.

## *Summary*

This tool is a compensator calculation and library code generator dedicated to dsPIC33A 32-bit DSCs. It converts analog (S-domain) compensator designs into discrete-time (Z-domain) IIR filters from 1P1Z up to 6P6Z, and generates the matching dsPIC33A library code in Q31 fixed-point or 32-bit floating-point format.
The compensator is described in a `JSON` configuration file as an integrator pole, zeros and poles, with their frequencies in Hz.
The tool provides two scripts, both driven by the same `JSON` file and both callable from the GUI:

1. `nPnZ_compensator.py` computes the coefficients and generates:
   - A Bode plot of the compensator transfer function (PDF):
     - In the analog domain
     - In the digital domain (bilinear transform)
     - With and without phase erosion (calculation delay seen by the loop as a loss of phase)
     - With the open-loop response (plant + compensator) when plant data is given
   - A C `header file` declaring the coefficients of the equivalent IIR filter in one of the two dsPIC33A formats:
     - 32-bit fractional fixed point format Q31 `(int32_t)` with dual bit-shift scaling (one scaler for A terms, one for B terms)
     - 32-bit floating point format `(float)`
     - (Legacy: the script can still write a 16-bit Q15 `(int16_t)` coefficient header, but there is no dsPIC33A library for it.)
2. `_code_generators/generate_compensator.py` generates the dsPIC33A compensator library source files (`.c`, `.h`, plus `.s` for Q31) from C templates, for the Q31 and FLOAT formats and the 1P1Z to 6P6Z filter types. The generated `.c` includes the coefficient header.

To design several compensators, create one `JSON` file per compensator in the same `compensator_tool` folder, each with its own `name` and file names.

## *Command-Line Usage*

The GUI only calls the two scripts below; you can run them yourself from a terminal opened in the `compensator_tool` folder.
Run them from that folder: the Bode plot (`./_output_docs/`) and plant data file paths are relative to the current folder.

1. Install the dependencies (see step 2 of Getting Started):

   ```bash
   python -m pip install numpy scipy control matplotlib fxpmath
   ```

   If a package is missing, `nPnZ_compensator.py` stops and prints the `pip install` command to run.

2. Generate the coefficients and the Bode plot:

   ```bash
   python nPnZ_compensator.py dpsk4_buck_Q31_vcomp.json
   ```

   - Always pass the configuration file. Without an argument the script looks for `./_config/filter_config.json`, which isn't shipped with the tool.
   - A Bode plot window opens; the script finishes when you close it.
   - The `h_file_output_folder` folder must already exist.

3. Generate the library files:

   ```bash
   python _code_generators/generate_compensator.py -j dpsk4_buck_Q31_vcomp.json -o ./..
   ```

   | Option | Meaning |
   | :- | :- |
   | `-j FILE` (or the `.json` path as first argument) | Read `type`, `coefficient_format`, `name` and `h_file_name` from the configuration file |
   | `3P3Z Q31 my_comp` | Alternative to `-j`: filter type, coefficient format and name given directly |
   | `-o FOLDER` | Output folder, created if needed. Default: `_code_generators/generated/` |
   | `-c NAME` | Coefficient header name to `#include`, without `.h`. Overrides `h_file_name` |
   | `-l`, `--list` | List the available template sets |

   Existing files in the output folder are overwritten. Unlike the GUI, the script doesn't copy the coefficient header into the output folder: use the same folder for `h_file_output_folder` and `-o`, or copy the header yourself.

## *Config File Content*

Example (configuration of the Q31 example project):

```json
{
    "name": "dpsk4_buck_Q31_vcomp",
    "h_file_name": "DPSK4_BUCK_Q31_vcomp_coefficients.h",
    "bode_plot_output_file_name": "DPSK4_BUCK_Q31_Compensator_Bode_Plot.pdf",
    "h_file_output_folder": "./..",
    "library_output_folder": "./..",
    "type": "3P3Z",
    "version": "1.0.0",
    "description": "3P3Z Buck Voltage Compensator for DPSK4, for Q31 Fixed point format",
    "author": "Anthony PELE - M24683",
    "company": "Microchip Technology Inc.",
    "date": "2026-12-07",
    "plant_data_file": "PLANT.txt",
    "filter_parameters": {
        "BODE_PLOT_MIN_FREQ_10powerN": 0,
        "BODE_PLOT_MAX_FREQ_10powerN": 6,
        "BODE_PLOT_NB_POINTS": 1000,
        "SAMPLING_FREQUENCY_HZ": 250000.0,
        "ESTIMATED_DIGITAL_FILTER_TIME_DELAY_IN_S": 4e-07,
        "ESTIMATED_ADC_TRIGGER_POINT_DELAY": 1e-06,
        "coefficient_format": "Q31",
        "frequencies_Hz": {
            "Integrator_pole": [{"frequency": 90.0, "type": "Integrator"}],
            "Zeros": [{"frequency": 2551.0, "type": "Zero"}, {"frequency": 3827.0, "type": "Zero"}],
            "Poles": [{"frequency": 80000.0, "type": "Pole"}, {"frequency": 170000.0, "type": "Pole"}]
        }
    }
}
```

| Field | Required | Meaning |
| :- | :- | :- |
| `name` | Yes | Compensator name, used as prefix of the generated macros (upper case), library files and functions (lower case). Letters, digits and underscores only, not starting with a digit. |
| `h_file_name` | Yes | File name of the generated coefficient header. The library `#include`s it with this exact case. |
| `bode_plot_output_file_name` | Yes | File name of the Bode plot PDF, always written to `./_output_docs/`. |
| `h_file_output_folder` | No | Folder of the coefficient header, relative to `compensator_tool`. Default: `./_output_docs`. The folder must exist. Doesn't affect the Bode plot. |
| `library_output_folder` | No | Folder of the library files. Used by the GUI only; on the command line use `-o`. Defaults to `h_file_output_folder`. |
| `type` | Yes for library files | `1P1Z` to `6P6Z`. Selects the library template. The GUI checks that it matches the number of poles and zeros; `nPnZ_compensator.py` doesn't use it. |
| `description`, `version`, `author`, `company` | No | Copied into the comment block of the coefficient header. |
| `date` | No | Written by the GUI; not used by the scripts. |
| `plant_data_file` | No | Tab-separated plant Bode data: frequency (Hz), magnitude (dB), phase (°), one header line. Adds the open-loop plots (plant + digital compensator). Path relative to the current folder. If the file can't be read, a message is printed and the plant plots stay empty. |
| `BODE_PLOT_MIN_FREQ_10powerN`, `BODE_PLOT_MAX_FREQ_10powerN` | Yes | Bode plot range from 10<sup>min</sup> to 10<sup>max</sup> Hz. |
| `BODE_PLOT_NB_POINTS` | Yes | Number of Bode plot points. No effect on the coefficients. |
| `SAMPLING_FREQUENCY_HZ` | Yes | Rate at which the compensator is executed, used for the bilinear transform. |
| `ESTIMATED_DIGITAL_FILTER_TIME_DELAY_IN_S`, `ESTIMATED_ADC_TRIGGER_POINT_DELAY` | Yes | Calculation delay Td and ADC trigger delay Tadc, used for the "with erosion" phase curves only: phase − 360·f·Td·(Ts − Tadc)/Ts. |
| `coefficient_format` | Yes | `Q31` or `float` (or `FLOAT`), case-insensitive: the two dsPIC33A library formats. `Q15` is still accepted for a legacy coefficient header only; there is no Q15 library. |
| `Integrator_pole` | Yes | Exactly one entry: the pole at origin. Its frequency fP0 is where the integrator alone has 0 dB gain, so it sets the compensator gain. |
| `Zeros`, `Poles` | Yes | n-1 entries each for an nPnZ filter (the bilinear transform adds the n-th zero). |

## *Output File Content*

- **Bode plot PDF**, `_output_docs/<bode_plot_output_file_name>`, comparing analog (S) and digital (Z) responses, with and without the ***estimated*** phase erosion.
  Example without plant data:

<div>
<img src="./compensator_tool/_source_docs/DPSK4_BUCK_Q31_Compensator_Bode_Plot _example_pdf.png" width="700"/>
</div>

- Example with plant data (`plant_data_file`), adding the open-loop response:

<div>
<img src="./compensator_tool/_source_docs/DPSK4_BUCK_Q31_Compensator_Bode_Plot.png" width="700"/>
</div>

- **Coefficient header**, `<h_file_output_folder>/<h_file_name>`. It starts with a comment block (generation date, source configuration, description, sampling frequency, difference equation, pole and zero frequencies), followed by the coefficient macros. Coefficients of the Q31 example (comments shortened):

  ```c
  // DSP IIR Filter Coefficients for Compensator: dpsk4_buck_Q31_vcomp in Q31 format
  #define DPSK4_BUCK_Q31_VCOMP_A1                          (int32_t) 0x51494F7C  // original: 0.635049758671091, ...
  #define DPSK4_BUCK_Q31_VCOMP_A2                          (int32_t) 0x2E97414C  // original: 0.36399093867168936, ...
  #define DPSK4_BUCK_Q31_VCOMP_A3                          (int32_t) 0x001F6F36  // original: 0.0009593026572195627, ...
  #define DPSK4_BUCK_Q31_VCOMP_B0                          (int32_t) 0x455E9644  // original: 0.2709745328949336, shifted: 0.5419490657898672, ...
  #define DPSK4_BUCK_Q31_VCOMP_B1                          (int32_t) 0xC54E5091  // original: -0.22927376240785494, ...
  #define DPSK4_BUCK_Q31_VCOMP_B2                          (int32_t) 0xBB06A74C  // original: -0.2694297255949458, ...
  #define DPSK4_BUCK_Q31_VCOMP_B3                          (int32_t) 0x3B16ED00  // original: 0.23081856970784273, ...
  #define DPSK4_BUCK_Q31_VCOMP_A_TERMS_BIT_SHIFT_SCALING   (int32_t) 0  // Common Bit Shift Scaling for A Terms
  #define DPSK4_BUCK_Q31_VCOMP_B_TERMS_BIT_SHIFT_SCALING   (int32_t) 1  // Common Bit Shift Scaling for B Terms
  ```

  - The A coefficients are sign-inverted (A_dsp = −A) so the DSP only uses multiply-accumulate and add operations.
  - Q31 (and legacy Q15): each coefficient is stored multiplied by 2<sup>shift</sup> (above, B0 = 0.27097 is stored as 0.54195 with shift 1), with one common shift for the A terms and one for the B terms. The generated library applies these shifts.
  - Float: coefficients are written with 9 significant digits, enough to reproduce each 32-bit float value exactly, e.g. `(float) 0.635049759`.

- **Console output** summarizing the filter, the analog and digital transfer functions, the A/B coefficients and the generated header content.

## *Using the Generated Library in C*

- **Q31**: see step 9 of Getting Started. `<name>_Update()` reads the source, computes the error and the filter, clamps the output to `Limits` and writes it to `Ports.Target.handle`.
- **FLOAT**: same structure with `float` ports. `<name>_Update()` returns the clamped output and doesn't write to the target. Excerpt from the FLOAT example `main.c`:

  ```c
  dpsk4_buck_float_vcomp_Initialize(&dpsk4_buck_float_vcomp);
  dpsk4_buck_float_vcomp.Ports.ControlReference.handle = &ref_vbuck;   // float
  dpsk4_buck_float_vcomp.Ports.Source.handle = &vout;                  // float
  dpsk4_buck_float_vcomp.Ports.Target.handle = &duty;                  // float
  dpsk4_buck_float_vcomp.Limits.MinOutput = 0.1f;
  dpsk4_buck_float_vcomp.Limits.MaxOutput = 0.8f;
  dpsk4_buck_float_vcomp.Status.bits.Enable = true;

  // in the ADC interrupt
  *dpsk4_buck_float_vcomp.Ports.Target.handle = dpsk4_buck_float_vcomp_Update(&dpsk4_buck_float_vcomp);
  PG1DC = (uint32_t) (*(dpsk4_buck_float_vcomp.Ports.Target.handle) * PG1PER);
  ```

- Both formats also provide `<name>_Reset()`, `<name>_Precharge()` (pre-biased start) and `<name>_PTermUpdate()` (plant measurement only, not for normal operation).

## *Version History*

- **v2.3** (2026-12-08): Library template and float precision changes
  - Q31 library templates (1P1Z to 6P6Z) now define the `<name>_coefficients` and `<name>_histories` arrays in the generated `<name>.c`. **Migration:** remove these two definitions from your application code (e.g. `main.c`) when regenerating, otherwise the link fails with `multiple definition`.
  - Float coefficients are no longer rounded to 6 decimals; they are written with 9 significant digits, enough to reproduce each 32-bit float value exactly.
  - Documentation: added Getting Started, command-line usage of the library generator and the configuration field reference; corrected outdated statements. The v2.3 documentation was drafted with AI assistance; review it before release.

- **v2.2** (2026-10-14): New features
  - Added configurable `h_file_output_folder` JSON config field to specify destination folder for generated C header files (defaults to `./_output_docs`)
  - Added original coefficient values and quantization error % in Q31/Q15 header file comments

- **v2.0** (2026-10-14): Bug fixes
  - Fixed missing parentheses on `Harmonize_DSP_Coefficients_Scaling_Q31()` and `_Q15()` method calls (were no-ops)
  - Fixed Q15 header output incorrectly using Q31 bit-shift scaling values instead of Q15 values
  - Fixed `Fs` variable scope issue in `Update_filter_from_s_polynoms_update()` (now uses `self.Fs`)
  - Fixed bare `except` clause narrowed to `except KeyError` to avoid masking unrelated errors

- **v1.0** (2025-11-26): Initial release
  - Basic filter configuration GUI
  - Support for 1P1Z to 6P6Z filters
  - Float, Q15, and Q31 coefficient formats
  - Auto-generation of filenames
  - Direct integration with nPnZ_compensator.py

## *Contact / troubleshooting*

- Author: Anthony PELE (MICROCHIP TECHNOLOGY INC.)
- To raise issues or change/upgrade requests, please send an email to following address (answer is not guaranteed)
  <a href="mailto:anthony.pele@microchip.com">anthony.pele@microchip.com</a>

## *License and Disclaimer*

This is a community tool, not an official Microchip release; support is best-effort.

SOFTWARE IS “AS IS.” NO WARRANTIES, WHETHER EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS SOFTWARE, INCLUDING ANY IMPLIED WARRANTIES OF NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE. IN NO EVENT WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY KIND WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF MICROCHIP HAS BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE FORESEEABLE. TO THE FULLEST EXTENT ALLOWED BY LAW, MICROCHIP’S TOTAL LIABILITY ON ALL CLAIMS RELATED TO THE SOFTWARE WILL NOT EXCEED AMOUNT OF FEES, IF ANY, YOU PAID DIRECTLY TO MICROCHIP FOR THIS SOFTWARE.

<div>
<img src="./compensator_tool/_source_docs/microchip-logo2.png" width="200"/>
</div>
