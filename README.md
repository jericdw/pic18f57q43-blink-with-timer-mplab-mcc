<!-- Please do not change this logo with link -->
[![MCHP](images/microchip.png)](https://www.microchip.com)

# Blink with Timer

This example shows how to configure an LED to blink periodically using a timer.  The drivers for the timer are generated using the MPLAB Code Configurator (MCC).

## Related Documentation

- [MPLAB Code Configurator](https://www.microchip.com/en-us/development-tools-tools-and-software/embedded-software-center/mplab-code-configurator)
- [PIC18F57Q43 Data Sheet](https://ww1.microchip.com/downloads/en/DeviceDoc/PIC18F27-47-57Q43-Data-Sheet-DS40002147E.pdf)
- [PIC18F57Q43 Family Product Page](https://www.microchip.com/wwwproducts/en/PIC18F57Q43)

## Software Used

Verified against Microchip's current downloads (December 2026):

- [Visual Studio Code](https://code.visualstudio.com/) with the [MPLAB Extension Pack](https://marketplace.visualstudio.com/items?itemName=Microchip.mplab-extension-pack) (`Microchip.mplab-extension-pack`)
- [MPLAB XC8](https://www.microchip.com/en-us/tools-resources/develop/mplab-xc-compilers/xc8) **4.00** (8 July 2026). This is a separate compiler install, not a VS Code extension. XC8 4.00 does not need a license.
- [PIC18F-Q_DFP](https://packs.download.microchip.com/) **1.31.492** (2 September 2026). XC8 3.10 and later do not ship device headers; the project passes this pack to the compiler.

The drivers in `src/` follow the current Melody TMR0 names (driver 3.0.0). They were updated in place. Regenerating them from scratch still requires the MCC GUI (`MPLAB MCC: Launch`). The checked-in `.mc3` is the original Melody **1.37.25** configuration and is kept under `legacy/` for the register settings only.

## Hardware Used
- [Microchip PIC18F57Q43 Curiosity Nano Evaluation Kit](https://www.microchip.com/Developmenttools/ProductDetails/DM164150) (DM164150). The onboard LED is RF3, active low. The onboard debugger is the Nano Debugger (PKOB nano).

## Setup in VS Code

Open the repository root (the folder that contains `.vscode`), not an old `.X` directory.

1. Install the extensions VS Code recommends from `.vscode/extensions.json`. The one pack to install is `Microchip.mplab-extension-pack`. It pulls in MCC (`Microchip.mplab-code-configurator`), toolchain registration (`Microchip.toolchains`), the CMake build (`Microchip.runcmake`), the debugger (`Microchip.mplab-core-da`), and the data visualizer (`Microchip.mplab-data-visualizer`). There is no XC8 extension. If an older "XC compiler" extension was suggested when this repo was still an MPLAB X project, that suggestion is stale.
2. Install XC8 4.00 from the [XC8 download page](https://www.microchip.com/en-us/tools-resources/develop/mplab-xc-compilers/xc8) into the default directory (`/opt/microchip/xc8/v4.00` on Linux, `C:\Program Files\Microchip\xc8\v4.00` on Windows). Quit VS Code first if it is open. On Linux, run the `.run` installer as root.
3. In the Command Palette, run `MPLAB: List Toolchains`. If 4.00 is missing, run `MPLAB: Reinitialize toolchains registration`. For a non-default install path, run `MPLAB: Add Toolchain`. The project file selects `microchip.toolchains:xc8@4.00`.
4. On first open, accept the device-pack download for `PIC18F-Q_DFP` 1.31.492. Packs land in `~/.mchp_packs`. The version is recorded in `.vscode/pic18f57q43-blink-with-timer.mplab.json`.
5. Build with Ctrl+Shift+B, or `MPLAB CMake: Build`, and choose `pic18f57q43-blink-with-timer: default - Build`. Output is under `out/`.
6. Plug in the Curiosity Nano with USB. Program with `MPLAB: Program Device` and choose the tool `PKOB nano` (the onboard debugger). To debug, open Run and Debug, create a launch configuration, choose `MPLAB Debugger`, and select `PKOB nano`. The same list includes `Simulator` if you want to step without the board. No hardware programming was done in the change that added this section.

Command-line build, without VS Code, once XC8 and the pack are installed:

```bash
export PATH="/opt/microchip/xc8/v4.00/bin:$PATH"
# -mdfp points at the xc8/ directory inside the pack, not the pack root.
DFP="$HOME/.mchp_packs/Microchip/PIC18F-Q_DFP/1.31.492/xc8"
xc8-cc -mcpu=18F57Q43 -mdfp="$DFP" -std=c99 -Os \
  -o blink.elf \
  src/main.c \
  src/mcc_generated_files/system/src/*.c \
  src/mcc_generated_files/timer/src/*.c
```

`-mdfp` is required. XC8 3.10 and later do not embed device support.

### Do you need MPLAB X IDE?

No. For this blink project, stay in VS Code.

Microchip's getting-started path installs the MPLAB Extension Pack and the XC compiler. It does not install MPLAB X IDE. The product page describes the extensions as a lightweight alternative to the IDE, and the migration guide maps project create, build, MCC, program, debug, the kit window, and I/O view onto VS Code commands.

| Task | In VS Code | Still outside VS Code |
| --- | --- | --- |
| Edit, build, pick XC8 | Extension pack + a normal XC8 install. `Microchip.toolchains` scans the standard compiler directories. | The compiler installer itself, from the XC8 page. |
| Device packs | Downloaded when the project opens, into `~/.mchp_packs`. | Nothing, unless you want a pack version the extension will not select. |
| MCC Melody | `MPLAB MCC: Launch`. Melody covers this PIC18. | The GUI. This repo cannot regenerate drivers by itself. MCC Classic is an MPLAB X plug-in and is not the VS Code MCC extension (that extension is Melody and Harmony). |
| Program and debug the Nano | Debug Adapter, tool `PKOB nano`. The Nano Debugger manual lists MPLAB Tools for VS Code as a supported front end. | A USB connection to the board. |
| Simulator | The debug adapter's tool list includes `Simulator`. | MPLAB X's simulator write-up (stimulus injection, trace, code coverage) is not what the VS Code migration guide promises. Use the board, or MPLAB X, if you need those. |
| Data Visualizer | `MPLAB: Data Visualizer`. | MPLAB X Data Visualizer plug-ins such as MPLAB Touch and the ML Data Collector do not load in the VS Code visualizer. |
| Other MPLAB X plug-ins | Not loaded. VS Code uses Marketplace extensions instead of `.nbm` plug-ins. | Install MPLAB X only for a plug-in that has no VS Code extension. |

Keeping both installed is optional and does not require a second compiler. XC8 installed for MPLAB X is the same install the toolchain extension discovers. User device packs in `~/.mchp_packs` are shared. Packs that shipped inside an MPLAB X install stay in that IDE's `packs` directory and are removed if you uninstall the IDE; user packs and the XC8 install remain. The practical cost of keeping MPLAB X is disk (the IDE plus its system packs) and two places to update. Use a VS Code profile for the MPLAB extensions so they stay out of unrelated workspaces.

One format limit: a VS Code MPLAB project does not import back into MPLAB X. This repo now uses `.vscode/pic18f57q43-blink-with-timer.mplab.json`. The old `nbproject/` makefiles were incomplete in the fork (they included `nbproject/Makefile-impl.mk`, which was not checked in) and have been removed.

Sources for this recommendation:

- [MPLAB Tools for VS Code](https://www.microchip.com/en-us/tools-resources/develop/mplab-tools-vs-code) (extensions, programmers, XC compilers, MCC, Data Visualizer; no IDE install in the feature list)
- [Extension setup](https://developerhelp.microchip.com/xwiki/bin/view/software-tools/ides/extensions/mplabx-to-vscode/setup/) (install the pack; XC compilers are scanned from the standard install path, including an existing MPLAB X install)
- [Feature mapping](https://developerhelp.microchip.com/xwiki/bin/view/software-tools/ides/extensions/mplabx-to-vscode/feature-mapping/) (project file is `.vscode/*.mplab.json`; build is CMake)
- [Migration guide DS40002665](https://ww1.microchip.com/downloads/aemDocuments/documents/MCU08/ProductDocuments/SupportingCollateral/MigrationGuide-MPLAB-X-IDE-MPLABTools-VSCode-DS40002665.pdf) (MCC Melody/Harmony in VS Code, Classic called out only for MPLAB X; `.nbm` plug-ins vs Marketplace extensions)
- [MPLAB Extension Pack](https://marketplace.visualstudio.com/items?itemName=Microchip.mplab-extension-pack), [Toolchain Support](https://marketplace.visualstudio.com/items?itemName=Microchip.toolchains), [MCC](https://marketplace.visualstudio.com/items?itemName=Microchip.mplab-code-configurator), [Debug Adapter](https://marketplace.visualstudio.com/items?itemName=Microchip.mplab-core-da) (`PKOB nano` and `Simulator`), [Data Visualizer](https://marketplace.visualstudio.com/items?itemName=Microchip.mplab-data-visualizer) (MPLAB X visualizer plug-ins are not compatible)
- [Nano Debugger manual](https://ww1.microchip.com/downloads/aemDocuments/documents/MCU08/ProductDocuments/UserGuides/Microchip-Nano-Debugger-Manual-DS50003996.pdf) section 10.2 (PKOB nano in MPLAB Tools for VS Code)
- [XC8 install](https://developerhelp.microchip.com/xwiki/bin/view/software-tools/compilers/xc8/install/) and [XC8 v4.00 PIC release notes](https://ww1.microchip.com/downloads/aemDocuments/documents/DEV/ProductDocuments/UserGuides/xc8-v4.00-full-install-release-notes-PIC.pdf) (license removed; device files come from a DFP)
- [Where DFPs are installed](https://developerhelp.microchip.com/xwiki/bin/view/software-tools/ides/x/projects/packs/dfps-install-location/) (user packs in `.mchp_packs`, shared across IDE installs; XC8 no longer bundles them)
- [MPLAB X simulator](https://developerhelp.microchip.com/xwiki/bin/view/software-tools/ides/x/debugging/simulator/) (stimulus, trace, coverage; this is the IDE simulator, not a VS Code feature list)

## Setup
The sections below are the original Melody 1.37 screenshots (MPLAB X, about 2021). They document the timer and pin choices that the current sources still implement: TMR0, FOSC/4, prescale 1:1024, requested period 0.5 s, TMR interrupt on, RF3 named `LED_PIN`. In current VS Code those choices are made after `MPLAB MCC: Launch`, not from the MPLAB X MCC plug-in shown here. Loading `legacy/pic18f57q43-blink-with-timer-mplab-mcc.mc3` into a new MCC will not reliably reproduce this tree; create a new MCC configuration and re-apply the settings if you need to regenerate.

### Timer Driver
The Timer Driver is added to the project by locating it in the Device Resources pane on the left side in MCC. Within the Drivers menu (expand if needed, red box in image below)timer menu (expand if needed, green box in image below), click on the green plus next to where it says TMR0 (blue box in image below)

*Device Resources*

![MCC - Adding Timer Driver](images/MCC_add_timer_driver.PNG)


When the Timer Driver is added, it is shown in the Project Resources and in the Builder view as seen below.  

*Project Resources - TMR0*

![MCC - Project Resources with Timer](images/MCC_project_resources_tmr_added.PNG)

*Builder*

![MCC - Builder with Timer](images/MCC_builder_tmr_added.PNG)

If you click the '+' button at the top of the System Firmware box, it will expand to show what is in the above image.  From here, clicking the 'Pins' box will open the Pins Grid View.  To utilize that view, see the "Pin Configuration" section below.

### Timer Configuration
The Timer needs to be configured properly in order to generate the correct driver.  There are a few possibilities of what you will see on your screen.  Feel free to skip ahead to the image that matches what you see on your screen.

There should be a tab on the right side that says "TMR0", click it (red box, see image below).

*TMR0 tab is vertical on the right*

![MCC - Nav to Tmr Config 1](images/MCC_nav_to_tmr_config_1.PNG)


Next click on the little black solid circle in the upper right of the screen (red box, see image below).

*TMR0 tab is selected, menu is behind builder tab*

![MCC - Nav to Tmr Config 2](images/MCC_nav_to_tmr_config_2.PNG)

The changes are highlighted by the red boxes (see image below):
- **Clock Prescaler** needs to change to 1:1024 (this will change the upper and lower bounds of the **Requested Period(s)** section)
- **Clock Source** needs to change to FOSC/4
- **Requested Period(s)** needs to change to 0.5 (this value represents the time between blinks, this number can be changed to any value within the provided bounds)
- **TMR Interrupt** is enabled (blue switch background)

*TMR0 Configuration tab*

![MCC - Tmr Config menu](images/MCC_tmr_config_menu.PNG)


### Interrupt Configuration
Just like the Timer Configuration skip ahead to the image that matches what you see on screen.

Click on the vertical Interrupt Manager tab on the right side (red box, see image below).

*Interrupt Manager tab is vertical on the right*

![MCC - Nav to Int menu](images/MCC_nav_to_int_menu_1.PNG)

NOTE: You may have the tab on the right in a different order

Now click on the little black solid circle in the upper right of the screen (red box, see image below).

*Interrupt Manager tab is selected, menu is behind TMR0 tab*

![MCC - Nav to Int Menu 2](images/MCC_nav_to_int_menu_2.PNG)


Now, the correct settings are selected in the configuration window.  There should not be any needed changes (see image below).

*Interrupt Manager tab*

![MCC - Int menu](images/MCC_Int_menu.PNG)


### Pin Configuration
The Pin controlling the onboard LED on the Curiosity Nano board was configured using the Pins Grid View.  The Pins Grid View is accessed by clicking on the Pins line in Project Resources.

*Project Resources - Pins*

![MCC - Open Pin Manager](images/MCC_project_resources_pins.PNG)


Then the pin connected to the LED, RF3, was selected as an output by clicking the corresponding padlock symbol (red box, see image below).

*Pins Grid View*

![MCC - Set Pin to Output](images/MCC_pins_grid_view.PNG)


The pin was also configured with a custom name to make the generated API more readable.  No other pin setting were modified.

*Custom Pin Name*

![MCC - Custom Pin Name](images/MCC_pins_custom_name.PNG)


### Code Implementation
Click Generate within the Project Resources Menu.

*Generate the code*

![MCC - Generate Code](images/MCC_generate_code.png)


First, the code needs an additional function to operate correctly.  This function uses the pin manager API to toggle the LED on and off.

```c
static void LED_PIN_ISR(void)
{
    LED_PIN_Toggle();
}
```

`main` then turns the LED off, registers that function for the TMR0 period match, starts the timer, and enables interrupts. `TMR0_PeriodMatchCallbackRegister` is the current name of the old `Timer0_OverflowCallbackRegister`. On this 8-bit timer the interrupt is a period match; the blink period is the same ~0.5 s.

```c
int main(void)
{
    SYSTEM_Initialize();
    LED_PIN_SetHigh();
    TMR0_PeriodMatchCallbackRegister(LED_PIN_ISR);
    TMR0_Start();
    INTERRUPT_GlobalInterruptEnable();
    while (1)
    {
    }
}
```
## Operation
After having flashed the application to the PIC18F57Q43 Curiosity Nano, the onboard LED is blinking on and off.

*Final Result - LED Blink*

![Curiosity Nano Onboard LED Blinking](images/Curiosity_Nano_LED_Blink_with_timer.gif)

## Summary

The example has shown how MCC can be used to configure the pins of the PIC18F57Q43 device.
