<div>
<img src="./_source_docs/microchip-logo2.png" width="200"/>
</div>

The dsPIC33A Digital Compensator Tool can also be used standalone from the command line without this GUI.
[Link to standalone command-line User&#39;s Guide](./README.md)

New to the tool? Follow the step-by-step *Getting Started* section at the top of the [README](./README.md): it builds the Q31 example compensator with this GUI.

# *dsPIC33A Digital Compensator Tool - Filter Configuration GUI Documentation*

**Compensator calculation and library code generator for dsPIC33A 32-bit DSCs, in Q31 fixed-point or 32-bit floating-point format, for nPnZ compensators from 1P1Z up to 6P6Z.**

> [!WARNING]
> **Q31 fractional implementation: dual bit-shift scaling architecture**
>
> The Q31 library uses a **dual bit-shift architecture**: one bit-shift scaler for the A-terms and one for the B-terms. It also supports a normalization bit-shift at the input (pre-scaler) and at the output (post-scaler) of the compensator.
>
> - **A-terms and B-terms bit-shift scaling: managed by the tool, no user action needed.** The tool computes them and writes them to the coefficient header (`<NAME>_A_TERMS_BIT_SHIFT_SCALING`, `<NAME>_B_TERMS_BIT_SHIFT_SCALING`); the generated `<name>.c` loads them into `<name>_post_shift_A` and `<name>_post_shift_B`.
> - **Input normalization bit-shift (pre-scaler): managed by the user.** `<name>_pre_shift` (default `8`) shifts the control error input (control reference − feedback) before the filter computation.
> - **Output normalization bit-shift (post-scaler): managed by the user.** `<name>_post_scaler` (default `0`) shifts the compensator output before clamping.
> - **Set `<name>_pre_shift` and `<name>_post_scaler` yourself, directly in the generated `<name>.c`**, to match your ADC and PWM scaling. "Generate Library Files" overwrites `<name>.c`: re-apply your values after each library regeneration. "Generate Coefficients" only rewrites the coefficient header, so the A-terms and B-terms scalers are updated automatically.

## *Overview*

The Filter Configuration Generator GUI is the front end of the dsPIC33A Digital Compensator Tool: a compensator calculation and library code generator for dsPIC33A 32-bit DSCs, in Q31 fixed-point or 32-bit floating-point format, for nPnZ (n-Pole n-Zero) compensators from 1P1Z up to 6P6Z. This Python/Tkinter GUI lets you create, edit and manage the compensator configuration files. It calls the `nPnZ_compensator.py` script to generate the filter coefficients and the `_code_generators/generate_compensator.py` script to generate the dsPIC33A compensator library source files (`.c`, `.h` and `.s` for Q31; `.c` and `.h` for float). The legacy Q15 format remains available in the GUI for the coefficient header only.

## *Requirements*

### *System Requirements*

- Python 3.10 or higher (`nPnZ_compensator.py` uses `match` statements)
- Operating System: Windows, Linux, or macOS

### *Python Dependencies*

- `tkinter` for the GUI itself (part of the standard python.org installer)
- `numpy`, `scipy`, `control`, `matplotlib`, `fxpmath` for "Generate Coefficients":

  ```bash
  python -m pip install numpy scipy control matplotlib fxpmath
  ```

### *Additional Files*

- `nPnZ_compensator.py` and its modules (`Qn_Fractional_lib.py`, `get_plant_from_txt.py`, `check_packages.py`, `header_gen/`) - The coefficient generation script (must be in the same directory)
- `_code_generators/generate_compensator.py` and `_code_generators/templates/` - The
  dsPIC33A library source generator and its Q31 and float C templates (1P1Z to 6P6Z), required by "Generate Library Files"

## *Installation*

1. Ensure Python 3.10+ and the dependencies above are installed
2. Copy the whole `compensator_tool` folder into your project (typically the root folder of your MPLAB X or VS Code project). Keep its content together: the GUI looks for the scripts next to `filter_config_gui.py`.
3. From a terminal opened in the `compensator_tool` folder, run the GUI without parameter (it will load the default configuration):

   ```bash
   python filter_config_gui.py
   ```

   or run the GUI with an existing configuration file as parameter to load it:
   ```bash
   python filter_config_gui.py dpsk4_buck_Q31_vcomp.json
   ```

## *User Interface Layout*

The GUI is organized into three main sections, with the action buttons (see Action Buttons) at the bottom.
The example below shows the GUI with the configuration of the DPSK4 Q31 example (`dpsk4_buck_Q31_vcomp.json`):

<div>
<img src="./_source_docs/filter_config_gui_main_window.png" width="900" alt="Filter Configuration Generator GUI with the Q31 example configuration"/>
</div>

### 1. General Information (Left Panel)

Contains metadata and identification fields for the filter:

- **Filter Name**: Unique identifier for your filter configuration

  - Prefix of the generated C macros, functions and library file names: use letters, digits and underscores only, not starting with a digit
  - Each change of this field regenerates the two file names below, so set the Filter Name first
  - Example: `dpsk4_buck_float_vcomp`
- **C Code .h Header File Name (Generated)**: File name of the coefficient header

  - Auto-generated from Filter Name but remains editable
  - Format: PascalCase with underscores + `.h` extension
  - Example: `Dpsk4_Buck_Float_Vcomp.h`
  - The library `.c` `#include`s this name with its exact case
- **Bode Plot pdf file name (Generated)**: Output filename for the Bode plot

  - Auto-generated from Filter Name but remains editable
  - Format: PascalCase with underscores + `_Bode_Plot.pdf`
  - Example: `Dpsk4_Buck_Float_Vcomp_Bode_Plot.pdf`
  - Always written to the `_output_docs` folder of the tool
- **Header .h File Output Folder**: Destination folder for the generated C header file

  - Editable text field with a "Browse..." button to select a folder
  - Stores a relative path from the script directory (`./..` is the folder containing `compensator_tool`, typically the project root)
  - The folder must already exist
  - Default: `./_output_docs`
- **Library Files Output Folder**: Destination folder for the generated library source
  files (`.c`, `.h`, and `.s` for Q31)

  - Editable text field with a "Browse..." button to select a folder
  - Stores a relative path from the script directory
  - Used by the "Generate Library Files" button
  - Defaults to the Header .h File Output Folder, including when loading a configuration
    saved before this field existed
- **Filter Type**: Dropdown selection for filter topology

  - Options: 1P1Z, 2P2Z, 3P3Z, 4P4Z, 5P5Z, 6P6Z (each one has a dsPIC33A library template in Q31 and in float)
  - Default: 3P3Z
  - Selects the library template, and must match the number of zeros and poles (see Frequencies Configuration)
- **Author**: Name and identifier of the filter designer

  - Example: `Anthony PELE - M24683`
- **Description**: Multi-line text field for filter documentation

  - Describe the purpose and application of the filter

**Auto-generated fields (not shown in UI):**

- Version: Always set to "1.0.0", including when the loaded configuration had another version
- Company: Always set to "Microchip Technology Inc."
- Date: Automatically set to current date (YYYY-MM-DD format)

### 2. Filter Parameters (Right Panel)

Technical parameters for the filter design and Bode plot generation:

- **Bode Plot Min Freq (10^N)**: Minimum frequency for Bode plot as power of 10

  - Range: -10 to 10
  - Default: 0 (represents 10^0 = 1 Hz)
- **Bode Plot Max Freq (10^N)**: Maximum frequency for Bode plot as power of 10

  - Range: -10 to 10
  - Default: 6 (represents 10^6 = 1 MHz)
- **Bode Plot Nb Points**: Number of frequency points for Bode plot

  - Default: 1000
  - Higher values provide smoother plots but increase computation time
- **Sampling Frequency (Hz)**: Digital system sampling frequency

  - Units: Hertz (Hz)
  - Default: 500000 (500 kHz)
  - Must match the rate at which your firmware executes the compensator (e.g. half the PWM frequency if it runs every second interrupt)
- **Digital Filter Time Delay (s)**: Estimated computational delay

  - Units: Seconds
  - Default: 700e-9 (700 nanoseconds)
  - Accounts for digital processing latency
  - Only used for the "with erosion" phase curves of the Bode plot, no effect on the coefficients
- **ADC Trigger Point Delay (s)**: ADC sampling timing offset

  - Units: Seconds
  - Default: 1e-6 (1 microsecond)
  - Accounts for ADC conversion time and trigger timing
  - Only used for the "with erosion" phase curves of the Bode plot, no effect on the coefficients
- **Coefficient Format**: Number format for filter coefficients

  - dsPIC33A library formats:
    - **Q31**: Fixed-point Q31 format (32-bit signed, 1 sign + 31 fractional bits)
    - **float**: 32-bit floating point; coefficients written with 9 significant digits
  - Legacy option: **Q15** (16-bit signed, 1 sign + 15 fractional bits) is still listed, but produces a coefficient header only: there is no dsPIC33A library for it
  - Default: float
- **Plant Data File (optional)**: Path to a tab-delimited text file containing plant (power stage) Bode data (frequency, gain, phase)

  - Use the "Browse..." button to select a file, or type the path manually
  - When a plant file is provided, the Bode plot output will include an overlay of the open-loop response (plant + compensator) alongside the compensator-only plots
  - When left empty, only the compensator Bode plot is generated
  - When loading a JSON configuration that already contains a `"plant_data_file"` key, the field is automatically populated with that path
  - The plant data file is expected to be a tab-separated text file with columns: Frequency (Hz), Gain (dB), Phase (degrees), with a header row that is skipped during parsing
  - The Browse button stores an absolute path; a typed relative path is relative to the tool folder
  - `PLANT.txt` and `PLANT_FLOAT.txt`, shipped with the tool, are the plant data of the DPSK4 Q31 and FLOAT examples
  - Default: empty (no plant data)

### 3. Frequencies Configuration (Bottom Panel)

Defines the pole and zero locations for the filter transfer function.
An nPnZ filter needs the integrator pole plus **n-1 zeros and n-1 poles** (e.g. 3P3Z: 2 zeros and 2 poles; the bilinear transform adds the n-th zero). Both Generate buttons check this against the Filter Type and show an error if it doesn't match.

#### Integrator Pole

- Pole at origin (integrator), providing the DC gain and steady-state accuracy
- Its frequency fP0 is where the integrator alone has 0 dB gain, so it sets the overall compensator gain
- Fixed to one entry (cannot add/remove)
- Frequency in Hz
- Default: 1200 Hz

#### Zeros

- Add multiple zeros to shape the frequency response
- Each zero entry includes:
  - Frequency (Hz)
  - Type: Automatically set to "Zero"
- Use "+ Add Zero" button to add more zeros
- Use "Remove" button to delete individual zeros
- Default: Two zeros at 2551 Hz and 3827 Hz

#### Poles

- Add multiple poles to stabilize the filter
- Each pole entry includes:
  - Frequency (Hz)
  - Type: Automatically set to "Pole"
- Use "+ Add Pole" button to add more poles
- Use "Remove" button to delete individual poles
- Default: Two poles at 80000 Hz and 170000 Hz

## Action Buttons

### Load JSON

- Opens a file browser to select an existing JSON configuration file
- Default directory: Same folder as the Python script
- Loads all parameters from the selected file into the GUI
- Shows an error if the file isn't valid JSON or misses a field displayed by the GUI (including `author` and `description`, which the scripts themselves don't require)
- The loaded header and Bode plot file names are kept, even though setting the Filter Name normally regenerates them

### Save Configuration

Opens a file dialog to choose where to save the current configuration as a JSON file.

- **When a configuration file is already open** — loaded with "Load JSON", passed on the
  command line, or saved earlier in this session — the dialog opens in that file's folder
  with its name already filled in. Confirming writes back to the original JSON, so edits
  made in the GUI (including the Library Files Output Folder) update the file you opened.
  Change the name in the dialog to save a copy under a different name instead.
- **When no file is open yet** (a fresh session with the default configuration), the
  dialog opens in the script directory with `<filter_name>.json` filled in.
- If the dialog is cancelled, **nothing is saved** and every file is left as it was. Your
  edits stay in the GUI, so you can press Save again.
- Saving under a new name makes that file the current one, so the next save preselects it.

### Generate Coefficients

Performs the following actions:

1. Validates that the pole and zero counts match the selected filter type
2. Collects all current parameters from the GUI
3. Generates JSON configuration file with format: `<filter_name>.json`
4. Saves JSON file in the same directory as the Python script, overwriting a file of that name without asking
5. Executes: `python nPnZ_compensator.py <filter_name>.json`, which writes the coefficient header to the Header .h File Output Folder and the Bode plot PDF to `_output_docs`
6. Opens the Bode plot window. **Close it to let the script finish**: the GUI waits until then
7. Displays output in a popup window showing:
   - Configuration file path
   - Command executed
   - Standard output (STDOUT)
   - Standard error (STDERR)
   - Execution status

### Generate Library Files

Generates the dsPIC33A compensator library source files (1P1Z to 6P6Z, Q31 or float) from the C templates. Run this after
**Generate Coefficients**, since the generated `.c` includes the coefficient header.

Performs the following actions:

1. Validates that the pole and zero counts match the selected filter type
2. Collects all current parameters and saves `<filter_name>.json` in the script directory
3. Executes: `python _code_generators/generate_compensator.py -j <filter_name>.json -o <library_output_folder>`
4. Writes the generated files **directly** into the Library Files Output Folder, creating
   it if needed. Files already present are overwritten without prompting.
5. Copies the coefficient header into the same folder, so the generated `.c` and the
   header it includes sit together and the result compiles as a self-contained set
6. Displays output in a popup window, in the same format as Generate Coefficients

Files produced depend on the coefficient format:

| Format | Files |
| :- | :- |
| `Q31` | `<name>.c`, `<name>.h`, `<name>_asm.s`, `npnz32b.h`, `npnz32b.inc` |
| `float` | `<name>.c`, `<name>.h`, `npnz32b_float.h` |
| `Q15` (legacy) | None: there is no Q15 library, the generator stops with "no template library for coefficient format 'Q15'" |

The generated `<name>.c` defines the coefficient and history arrays (`<name>_coefficients`,
`<name>_histories`) and the controller object `<name>`. Don't define them again in your
application code: since v2.3 this also applies to Q31, and a second definition fails the link
with `multiple definition`.

The coefficient header named by **Header .h File Name** is copied in alongside these.
When the Library and Header output folders are the same, it is already in place and is
left untouched rather than copied over itself. The copy is skipped when the generator
fails, so a failed run does not leave a header behind without its sources.

Generated filenames follow the template's lowercase convention, so a filter named
`dpsk4_buck_Q31_vcomp` produces `dpsk4_buck_q31_vcomp.c`. The `#include` of the
coefficient header preserves the case of `h_file_name` exactly.

If the coefficient header named by **Header .h File Name** is not found in the Header .h
File Output Folder, the popup shows a note and generation continues — the `#include` will
not resolve until you run Generate Coefficients.

## *File Format*

### *JSON Configuration Structure*

```json
{
    "name": "filter_name",
    "h_file_name": "Filter_Name.h",
    "bode_plot_output_file_name": "Filter_Name_Bode_Plot.pdf",
    "h_file_output_folder": "./_output_docs",
    "library_output_folder": "./_output_docs",
    "type": "3P3Z",
    "version": "1.0.0",
    "description": "Description of the filter",
    "author": "Author Name",
    "company": "Microchip Technology Inc.",
    "date": "2025-11-26",
    "plant_data_file": "PLANT.txt",
    "filter_parameters": {
        "BODE_PLOT_MIN_FREQ_10powerN": 0,
        "BODE_PLOT_MAX_FREQ_10powerN": 6,
        "BODE_PLOT_NB_POINTS": 1000,
        "SAMPLING_FREQUENCY_HZ": 500000,
        "ESTIMATED_DIGITAL_FILTER_TIME_DELAY_IN_S": 7e-07,
        "ESTIMATED_ADC_TRIGGER_POINT_DELAY": 1e-06,
        "coefficient_format": "float",
        "frequencies_Hz": {
            "Integrator_pole": [
                {
                    "frequency": 1200,
                    "type": "Integrator"
                }
            ],
            "Zeros": [
                {
                    "frequency": 2551,
                    "type": "Zero"
                },
                {
                    "frequency": 3827,
                    "type": "Zero"
                }
            ],
            "Poles": [
                {
                    "frequency": 80000,
                    "type": "Pole"
                },
                {
                    "frequency": 170000,
                    "type": "Pole"
                }
            ]
        }
    }
}
```

## *Workflow Examples*

### *Example 1: Creating a New Filter Configuration*

1. Launch the GUI: `python filter_config_gui.py`
2. Enter general information:
   - Filter Name: `buck_converter_vmode`
   - Author: `John Doe - M12345`
   - Description: `Voltage mode buck converter compensator`
3. Set filter type: `3P3Z`
4. Configure filter parameters:
   - Sampling Frequency: 250000 Hz (250 kHz)
   - Coefficient Format: `Q31`
5. Set frequencies:
   - Integrator Pole: 800 Hz
   - Zeros: 3000 Hz, 5000 Hz
   - Poles: 50000 Hz, 100000 Hz
6. Click "Generate Coefficients", review the Bode plot, then close its window
7. Review output in popup window
8. Files generated:
   - `buck_converter_vmode.json` (in the tool folder)
   - `Buck_Converter_Vmode.h` (generated by nPnZ_compensator.py, in the Header .h File Output Folder, default `_output_docs`)
   - `Buck_Converter_Vmode_Bode_Plot.pdf` (generated by nPnZ_compensator.py, in `_output_docs`)
9. Click "Generate Library Files" to get the dsPIC33A 3P3Z Q31 library in the Library Files Output Folder: `buck_converter_vmode.c`, `buck_converter_vmode.h`, `buck_converter_vmode_asm.s`, `npnz32b.h` and `npnz32b.inc`

### *Example 2: Modifying an Existing Configuration*

1. Launch the GUI
2. Click "Load JSON"
3. Select your existing configuration file
4. Modify desired parameters
5. Click "Generate Coefficients" to regenerate

### *Example 3: Comparing Different Coefficient Formats*

1. Create base configuration with `float` format
2. Generate coefficients
3. Change Coefficient Format to `Q31`
4. Rename Filter Name to append `_q31`
5. Generate coefficients
6. Compare the output files

## *Tips and Best Practices*

### Filter Design Guidelines

1. **Pole-Zero Placement**:

   - Place zeros below the desired crossover frequency to boost gain
   - Place poles above crossover frequency to attenuate high-frequency noise
   - Integrator pole provides DC gain and steady-state accuracy
2. **Sampling Frequency**:

   - Choose at least 10x higher than the highest pole/zero frequency
   - Higher sampling rates provide better digital approximation
3. **Coefficient Format Selection**:

   - The tool targets dsPIC33A 32-bit DSCs: choose `Q31` (fixed-point library, C + assembly) or `float` (floating-point library, C)
   - Both formats have library templates for every filter type from 1P1Z to 6P6Z
   - `Q15` is a legacy option (limited dynamic range, coefficient header only, no dsPIC33A library)
4. **Naming Conventions**:

   - Use descriptive filter names: `<application>_<topology>_<version>`
   - Example: `buck_vmode_rev2`, `boost_cmode_final`

### Troubleshooting

**Issue**: "nPnZ_compensator.py not found" warning

- **Solution**: Ensure `nPnZ_compensator.py` is in the same directory as `filter_config_gui.py`

**Issue**: GUI window too small on high-DPI displays

- **Solution**: Adjust window size in code or use OS scaling settings

**Issue**: Cannot load JSON file

- **Solution**: Verify JSON syntax is valid using a JSON validator

**Issue**: The output popup shows `Missing required package(s): ...`

- **Solution**: Run the `python -m pip install ...` command printed in the popup, with the same Python interpreter as the GUI

**Issue**: The GUI seems frozen after "Generate Coefficients"

- **Solution**: The Bode plot window is open, possibly behind the GUI. Close it to let the script finish

**Issue**: The project link fails with `multiple definition of '_<name>_coefficients'` or `'_<name>_histories'`

- **Solution**: Since v2.3 the generated `<name>.c` defines these arrays. Remove their definitions from your application code (e.g. `main.c`)

**Issue**: Generated coefficients overflow in the legacy Q15 format

- **Solution**:
  - Reduce gain by adjusting pole/zero frequencies
  - Switch to Q31 format for higher dynamic range
  - Scale the input/output signals in your application

## *Advanced Usage*

### *Batch Processing*

Create multiple configurations programmatically:

```python
import json

base_config = {
    # ... base configuration ...
}

for freq in [50000, 100000, 150000]:
    config = base_config.copy()
    config["name"] = f"filter_{freq}Hz"
    config["filter_parameters"]["SAMPLING_FREQUENCY_HZ"] = freq
  
    with open(f"filter_{freq}Hz.json", 'w') as f:
        json.dump(config, f, indent=4)
```

### *Integration with Other Tools*

The JSON output can be used with:

- MATLAB/Octave for analysis
- Python control systems libraries (scipy.signal)
- Custom visualization tools
- Automated testing frameworks

## *Support and Contact*

For issues, questions, or feature requests related to the GUI, please contact your system administrator or the tool maintainer.

For issues with the `nPnZ_compensator.py` script, refer to its separate documentation.

## *Version History*

- **v2.3** (2026-12-08): Library template and float precision changes
  - Q31 library templates (1P1Z to 6P6Z) now define the `<name>_coefficients` and `<name>_histories` arrays in the generated `<name>.c`. **Migration:** remove these two definitions from your application code (e.g. `main.c`) when regenerating, otherwise the link fails with `multiple definition`.
  - Float coefficients are no longer rounded to 6 decimals; they are written with 9 significant digits, enough to reproduce each 32-bit float value exactly.
  - Documentation updated to match the GUI behaviour (Python 3.10+, editable header file name, Q15 without library templates, Bode window must be closed, pole/zero count check). The v2.3 documentation was drafted with AI assistance; review it before release.

- **v2.2** (2026-10-14): New features
  - Added "Save Configuration" button to save the current configuration to a new JSON file
  - Added configurable "Header .h File Output Folder" field with Browse button
  - Added `h_file_output_folder` JSON config field (defaults to `./_output_docs`)
  - Added original coefficient values and quantization error % in Q31/Q15 header file comments

- **v2.0** (2026-10-14): Bug fixes and improvements
  - **Bug fixes (nPnZ_compensator.py):**
    - Fixed missing parentheses on `Harmonize_DSP_Coefficients_Scaling_Q31()` and `_Q15()` method calls (were no-ops)
    - Fixed Q15 header output incorrectly using Q31 bit-shift scaling values instead of Q15 values
    - Fixed `Fs` variable scope issue in `Update_filter_from_s_polynoms_update()` (now uses `self.Fs`)
    - Fixed bare `except` clause narrowed to `except KeyError` to avoid masking unrelated errors
  - **Improvements (filter_config_gui.py):**
    - Added pole/zero count validation against selected filter type (e.g. 3P3Z expects 3 poles and 2 zeros in s-domain)
    - Added Plant Data File selector field with Browse button for optional plant Bode data overlay

- **v1.0** (2025-11-26): Initial release
  - Basic filter configuration GUI
  - Support for 1P1Z to 6P6Z filters
  - Float, Q15, and Q31 coefficient formats
  - Auto-generation of filenames
  - Direct integration with nPnZ_compensator.py

## *License and Disclaimer*

This is a community tool, not an official Microchip release; support is best-effort.

SOFTWARE IS “AS IS.” NO WARRANTIES, WHETHER EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS SOFTWARE, INCLUDING ANY IMPLIED WARRANTIES OF NON-INFRINGEMENT, MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE. IN NO EVENT WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY KIND WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF MICROCHIP HAS BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE FORESEEABLE. TO THE FULLEST EXTENT ALLOWED BY LAW, MICROCHIP’S TOTAL LIABILITY ON ALL CLAIMS RELATED TO THE SOFTWARE WILL NOT EXCEED AMOUNT OF FEES, IF ANY, YOU PAID DIRECTLY TO MICROCHIP FOR THIS SOFTWARE.

<div>
<img src="./_source_docs/microchip-logo2.png" width="200"/>
</div>
