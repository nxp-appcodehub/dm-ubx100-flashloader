# NXP Application Code Hub
[<img src="https://mcuxpresso.nxp.com/static/icon/nxp-logo-color.svg" width="100"/>](https://www.nxp.com)

## UBX100 flashloader demo application

The UBX100 flashloader demo application demonstrates how a host MCU can interact with the bootloader/flashloader of a target [UBX100][UBX100_NXP_LINK] to update its firmware. The application uses **Host Radio Modem Library (HRML)** APIs from the [UBX100 SDK][UBX100_SDK_GITHUB_LINK]. The application allows user interaction through a CLI interface, making it simple to trigger and follow the process. Also, the project contains a **python script** that converts a `.hex` or `.bin` file with the UBX100 firmware into a C code array. This array is stored in the host MCU memory as part of the application and serves as the source of data during the update process.

The platforms used by this example are the [FRDM-MCXN947][FRDM_MCXN947_NXP_LINK] as the host and the [OM-UBX100-001][OM-UBX100-001_NXP_LINK] as the target.

The bootloader/flashloader is a piece of dedicated code in the UBX100 ROM memory that allows it to update its firmware. Providing the **Radio Modem firmware** to a UBX100 IC is a crucial first step to enable it for operation. The bootloader/flashloader also enables on-the-field firmware updates possibilities.

<img src="images/Diagram_1.svg" alt="UBX100 memory simplified" width=60% height=0%>

The **UM12034 UBX100 Host Library API user manual** provides further information on the UBX100 bootloader/flashloader and relevant APIs. The document can be found as part of the **UBX100 SDK**. The SDK also provides the latest version of the **Radio Modem firmware**.

#### Boards: FRDM-MCXN947
#### Categories: Wireless Connectivity
#### Peripherals: SPI, TIMER, GPIO
#### Toolchains: MCUXpresso IDE

## Table of Contents

1. [Software](#step1)
2. [Hardware](#step2)
3. [Setup](#step3)
4. [Results](#step4)
5. [FAQs](#step5)
6. [Support](#step6)
7. [Release Notes](#step7)

## 1. Software<a name="step1"></a>

The demo application is delivered as a MCUXpresso project for the **FRDM-MCXN947** board. It uses the **HRML**, which can be found in the **UBX100 SDK**.

- MCUXpresso IDE: [25.6 [Build 136]][MCUXPRESSO_IDE_DOWNLOAD_LINK]
- MCUXpresso SDK: [FRDM-MCXN947 SDK v25.09.00][MCUXPRESSO_SDK_BUILD_LINK]
- UBX100 SDK: [v5.3.0][UBX100_SDK_GITHUB_LINK]

A simple tool to generate MCUXpresso SDKs for your target FRDM development platform is the [MCUXpresso SDK Builder][SDK_BUILDER_LINK].

For the **python script**, python [v3.9.12][PYTHON_LINK] was used by NXP during testing. Given that no custom or special libraries are used, other versions are expected to work.

To interact with the application, a terminal emulator software such as **putty** or **teraterm** is required.

### 1.1 Repository contents

The following 3 main elements can be found:

- In the [`source`](source/) folder:
  - Contains the flashloader demo application MCUXpresso project for the **FRDM-MCXN947** board.
- In the [`bin`](bin/) folder:
  - The compiled MCUXpresso project in `.hex` format (debug and release configurations)
- In the [`tools`](tools/) folder:
  - The **UBX100 Radio Modem firmware**. The same version as in the [UBX100 SDK][UBX100_SDK_GITHUB_LINK]
  - A **python script** to convert a target UBX100 `.hex` file into a header file `.h` with a C code array

>The application stores the C code array in the host MCU memory. It's used as the firmware source during the flashing process of the target UBX100.

### 1.2 Project structure

Once imported into MCUXpresso, the Project Explorer section offers a view of the project.

![MCUXpresso project structure](images/mcuxpresso_project_structure.png)

The most important elements are highlighted in green above. A brief explanation is offered in the table below:

| Element | Description |
| --- | --- |
| `cli\` | NXP source code used to enable CLI functionality for the application |
| `hrml\` | Host Radio Modem Library from the [UBX100 SDK][UBX100_SDK_GITHUB_LINK] |
| `main.c` | Provides the application entry point. Provides initialization, processing, and error handling functions. Provides a super loop |
| `ubx100_flashloader_app.c/.h` | Implementation of the flashloader demo application |
| `RadioModem_UBX100.h` | Header file generated with the python script provided in this repository. It contains the UBX100 **Radio Modem firmware** as an array |

The project is configured and ready to be built. All relevant include paths have been specified.

>An important note is the preprocessor define `OM_UBX100_001_REV_B=1` found in the project properties. It is used by the **HRML** HAL layer for GPIO selection. No changes are required when using the **OM-UBX100-001** revB board.

![MCUXpresso project properties](images/project_properties.png)

## 2. Hardware<a name="step2"></a>

The following hardware platforms are required:

- 1x [FRDM-MCXN947][FRDM_MCXN947_NXP_LINK]
- 1x [OM-UBX100-001][OM-UBX100-001_NXP_LINK]

## 3. Setup<a name="step3"></a>

### 3.1 Hardware set up

1. Connect the **OM-UBX100-001** board to the **FRDM-MCXN947** through the mikroBUS header
2. Connect an SMA antenna to the **OM-UBX100-001** board. The antenna must provide a 50 &Omega; impedance and be designed for the band you operate the board at. The board is designed for operation in the 868 MHz to 928 MHz band.
   - The **OM-UBX100-001** board doesn't come with an antenna
   - NXP used the following during development: [Amphenol Procom FLX 400/900-SMA, Product No. 140000214][AMPHENOL_ANTENNA_LINK]
   - **This step isn't necessary for this example as no RF operation is performed. Nonetheless, it's relevant for regular operation**

3. Connect the **FRDM-MCXN947** board to your computer using the USB-C cable provided. Ensure you use the port labeled as **MCU-LINK** as it has debug capabilities, including virtual COM features.

<img src="images/OM-UBX100-001_assy_shield_top_2048x1152_edit.png" alt="FRDM-MCXN947 + OM-UBX100-001 assembly" width=80% height=80%>

> In the  image, the **OM-UBX100-001** has the RF shield can mounted. This isn't the default assembly for the board. NXP recommends NOT to use the shield during normal operation.

### 3.2 Generating the UBX100 Radio Modem firmware .h file

The **python script** found in the [tools](tools/) folder can be used to convert a **UBX100** `.hex` into a `.h` file with a C core array with the file contents. The MCUXpresso project already has the necessary `.h` file as seen in the [project structure](#12-project-structure). Nonetheless, the script is provided as an example of how to transform a **UBX100** binary into an array that can be integrated in a custom project. Also, the script can be used to convert future releases of the **UBX100 Radio Modem firmware**.

> The UBX100 IC in the **OM-UBX100-001** board comes preprogrammed with the **Radio Modem firmware**. Standalone ICs are not and the host MCU must flash the IC in a custom application prior to regular operation.

1. Clone this repository to a known location on your PC. Take note of this location
2. Navigate to the `tools/ubx100_h_file_generator_python_script` folder
3. Follow the instructions in the `readme.txt` file to install the requirements
4. Double click on the `Create_H_File_from_HEX_or_Bin.py` file
5. A window pops up requesting a file to be selected. Choose the `RadioModem_UBX100.hex` file from the same folder
6. The script processes the file. In the folder where the selected `.hex` is located, a debug log folder and the `RadioModem_UBX100.h` file with the C code array are created

![Tools folder after succesful execution of the script](images/python_scrip_files.png)

### 3.3 Importing the project to the MCUXpresso IDE

Follow the steps below to import the MCUXpresso project from the repository to the MCUXpresso IDE:

1. Clone this repository to a known location on your PC. Take note of this location
2. Ensure that you have the **FRDM-MCXN947 v25.09.0 MCUXpresso SDK** installed in your MCUXpresso IDE
   1. Refer to the following [MCUXpresso IDE Knowledge Base article][MCUXPRESSO_SDK_IMPORT_KBA_LINK] for details
3. In the MCUXpresso IDE, navigate to **File/Import...**
4. In the **Import** pop-up window, select the option **General/Existing  Projects into Workspace**
5. Press the **Next >** button

![Import pop-up window](images/import_pop_up_window.png)

6. In the next step, press the **Browse** button and navigate to the `source` folder of your cloned repository
7. The `.project` file is used to identify a valid project and its properties. You see it listed under the **Projects:** text box
8. Select the option **Copy projects into workspace**
9. Press the **Finish** button

![Import pop-up window continued](images/import_pop_up_window_2.png)

10. The project can now be built and flashed to the target **FRDM-MCXN947** board
11. Press the **down arrow** in the `Build` button from the toolbar and select the desired build configuration. The project builds without warnings or errors
    - *Debug: Optimized for debugging*
    - *Release: Optimized for size*

![Build button](images/build_button.png)

12. In the **Project Explorer** view, the `debug` or `release` folders are now available depending on the used configuration. Inside, the `.axf` file can be found which is used to flash the target board

![Project explorer view after build](images/mcuxpresso_project_build.png)

13. Right-click on the `.axf` file and select the option **Show in >/System Explorer**
14. A window at the location of the file is opened. Take note of the path as it is used during flashing

### 3.4 Flashing the application to an FRDM-MCXN947

Flashing can be done either through the MCUXpresso IDE starting a debug session or by using the **LinkFlash** application. In the section below, programming using **LinkFlash** is explained.

**LinkFlash** is part of the [LinkServer][LINKSERVER_LINK_NXP] package from NXP and it's included in the MCUXpresso installation. It provides a GUI for programming target devices.

Press the Windows key in your computer and look for the **LinkFlash** application and launch it.

- Alternatively you can find the application in the MCUXpresso installation folder: `C:\nxp\MCUXpressoIDE_25.6.136\ide\LinkServer\LinkFlash.exe`

Once the application launches, the **LinkFlash** windows is displayed.

1. If your **FRDM-MCXN947** board is connected to your computer, its debug probe is automatically recognized
2. If not, connect the board and press the **Refresh** button. The probe is listed in the **Probe** text box
3. The **Device** text box is auto populated. Leave the **Protocol** option as SWD
4. Click the **Program** tab
5. Click the **Browse** button and navigate to the location of the `.axf` file to be flashed to the board. The path was identified in the previous [section](#33-importing-the-project-to-the-mcuxpresso-ide)
6. Ensure that the **Mass erase before programming** option is checked
7. Ensure that the **Reset target after programming** option is checked
8. Press the **Program** button
9. The **Log** view displays the operation details
10. If the operation is successful, the message **Operation completed successfully** can be seen in the corner. If the process fails, press the **Program** button again

![LinkFlash steps](images/linkflash_steps.png)

The **FRDM-MCXN947** board has been programmed with the application and it's ready to be executed.

### 3.5 Connecting to the FRDM-MCXN947 board

To interact with the application, a serial terminal emulator is required. The steps below use **teraterm** as a reference:

1. Launch the **teraterm** software
2. In the **New connection** window, select the option **Serial**. 
3. In the drop-down list, select the COM port assigned to your board. FRDM boards are listed generally as *MCU-Link VCom Port*
4. Press the **OK** button

![Tera Term new connection](images/tera_term_new_connection.png)

5. In **teraterm**, click the **Setup** menu and select the option **Serial port...**
6. In the **Serial port setup and connection** window, update the **Speed** field to 115200
7. Press the **New setting** button

![Tera term new setting](images/tera_term_new_setting.png)

The application is now ready to be interacted with.

## 4. Results<a name="step4"></a>

1. Press the **Reset** button on the **FRDM-MCXN947** board. The button is next to the USB-C port currently in use
2. In the **teraterm** window, the following text is visible indicating that the FRDM board is correctly programmed

![Tera term print after reset](images/tera_term_reset_print.png)

3. Click in the **teraterm** window and press **Enter** on your keyboard
4. The application:
   1. Initializes the **HRML**
   2. Calculates the relevant CRC values from the **UBX100 firmware** in the host memory 
   3. Request the target **UBX100** to calculate and provide the CRCs of its current firmware
   4. Compares the CRC values
5. If the CRC values match, it means the firmware in the host MCU and **UBX100** match, there's no need to update

![Tera term, no update required](images/tera_term_no_update_required.png)

6. Press **ESC** and then **Enter** to finish the application. A success message is displayed

![Tera term, success after skipping flashing](images/tera_term_success_no_flash.png)

7. Alternatively, type **1** and press **Enter** to force a firmware update. The application:
   1. Reactivates the **UBX100 flashloader**
   2. Erases the target **UBX100**
   3. Flashes the target **UBX100** with the **UBX100 firmware** in the host MCU
   4. Request the **UBX100** to calculate and provide the CRCs of the new firmware
   5. Compares the CRC values
   6. On success, the **flashloader cookie page** is set, the **UBX100** is locked and a success message is displayed

8. Press **Enter** to finish the application. A success message is displayed

![Tera term, success after flashing](images/tera_term_success_after_flash.png)

9. The application flashes the target automatically without further input when the **UBX100** has no firmware or when it differs from that in the host MCU.

## 5. FAQs<a name="step5"></a>

**Q: Do UBX100 parts come preprogrammed with the Radio Modem firmware?**

**A:** The **UBX100** in the **OM-UBX100-001** comes preprogrammed with the latest version of the Radio Modem firmware (as of the writing of this document that is v5.3.0). Standalone UBX100 ICs are NOT preprogrammed. To use them, the application in the hots MCU must provide the Radio Modem firmware to the target UBX100. The HRML provides APIs to interact with the bootloader/flashloader in the UBX100. Also, NXP provides a sample application in ACH on how to do this using the **FRDM-MCXN947** + **OM-UBX100-001** boards.

## 6. Support<a name="step6"></a>

- [UM12034: UBX100 Host Library API User Manual:](documents\UM12034_HostRadioModemLibrary_UserManual.pdf) This document provides details on evaluation hardware, signal routing, API descriptions and, code snippets for basic configuration and bootloader/flashloader use
- [Host Radio Modem Library API Help:](documents\Host_Radio_Modem_Library_API_Help.chm) Compressed HTML help file in the UBX100 SDK with details about the **HRML** API, files, data structures...
- [Getting Started with the OM-UBX100-001 Radio Evaluation Board:][OM_UBX100_001_GS_LINK] For details on **FRDM-MCXN947** and **OM-UBX100-001** set-up
- [UM12150: OM-UBX100-001 radio evaluation board:][UM12150_LINK] For details on the **OM-UBX100-001** radio evaluation board

> Both the getting started guide and UM12150 can be found in the [OM-UBX100-001][OM-UBX100-001_NXP_LINK] product page in the *Documentation* section.

Lastly, for details on the [FRDM-MCXN947][FRDM_MCXN947_NXP_LINK], refer to the *Documentation* section of the board product page.

#### Project Metadata

<!----- Boards ----->
[![Board badge](https://img.shields.io/badge/Board-FRDM&ndash;MCXN947-blue)]()

<!----- Categories ----->
[![Category badge](https://img.shields.io/badge/Category-WIRELESS%20CONNECTIVITY-yellowgreen)](https://mcuxpresso.nxp.com/appcodehub?category=wireless_connectivity)

<!----- Peripherals ----->
[![Peripheral badge](https://img.shields.io/badge/Peripheral-SPI-yellow)](https://mcuxpresso.nxp.com/appcodehub?peripheral=spi)
[![Peripheral badge](https://img.shields.io/badge/Peripheral-TIMER-yellow)](https://mcuxpresso.nxp.com/appcodehub?peripheral=timer)
[![Peripheral badge](https://img.shields.io/badge/Peripheral-GPIO-yellow)](https://mcuxpresso.nxp.com/appcodehub?peripheral=gpio)

<!----- Toolchains ----->
[![Toolchain badge](https://img.shields.io/badge/Toolchain-MCUXPRESSO%20IDE-orange)](https://mcuxpresso.nxp.com/appcodehub?toolchain=mcux)

Questions regarding the content/correctness of this example can be entered as Issues within this GitHub repository.

>**Warning**: For more general technical questions regarding NXP Microcontrollers and the difference in expected functionality, enter your questions on the [NXP Community Forum](https://community.nxp.com/)

[![Follow us on Youtube](https://img.shields.io/badge/Youtube-Follow%20us%20on%20Youtube-red.svg)](https://www.youtube.com/NXP_Semiconductors)
[![Follow us on LinkedIn](https://img.shields.io/badge/LinkedIn-Follow%20us%20on%20LinkedIn-blue.svg)](https://www.linkedin.com/company/nxp-semiconductors)
[![Follow us on Facebook](https://img.shields.io/badge/Facebook-Follow%20us%20on%20Facebook-blue.svg)](https://www.facebook.com/nxpsemi/)
[![Follow us on Twitter](https://img.shields.io/badge/X-Follow%20us%20on%20X-black.svg)](https://x.com/NXP)

## 7. Release Notes<a name="step7"></a>
| Version | Description / Update                           | Date                        |
|:-------:|------------------------------------------------|----------------------------:|
| 2.0.0     | Initial release on Application Code Hub        | December 10<sup>th</sup> 2025 |

[UBX100_NXP_LINK]: https://www.nxp.com/products/UBX100
[FRDM_MCXN947_NXP_LINK]: https://www.nxp.com/design/design-center/development-boards-and-designs/FRDM-MCXN947
[OM-UBX100-001_NXP_LINK]: https://www.nxp.com/design/design-center/development-boards-and-designs/OM-UBX100-001
[UBX100_SDK_GITHUB_LINK]: https://github.com/nxp-appcodehub/gs-ubx100-sdk.git
[SDK_BUILDER_LINK]: https://mcuxpresso.nxp.com/
[PYTHON_LINK]: https://www.python.org/downloads/release/python-3912/
[MCUXPRESSO_SDK_IMPORT_KBA_LINK]: https://community.nxp.com/t5/MCUXpresso-IDE-Knowledge-Base/Importing-an-MCUXpresso-SDK-into-MCUXpresso-IDE/ta-p/1101175
[AMPHENOL_ANTENNA_LINK]: https://amphenolprocom.com/products/portable-antennas/618-flx-400-900-sma
[LINKSERVER_LINK_NXP]: https://www.nxp.com/design/design-center/software/development-software/mcuxpresso-software-and-tools-/linkserver-for-microcontrollers:LINKERSERVER
[OM_UBX100_001_GS_LINK]: https://www.nxp.com/document/guide/getting-started-with-the-om-ubx100-001-radio-evaluation-board:GS-OM-UBX100-001
[UM12150_LINK]: https://docs.nxp.com/bundle/UM12150/page/topics/introduction.html
[MCUXPRESSO_IDE_DOWNLOAD_LINK]: https://www.nxp.com/design/design-center/software/development-software/mcuxpresso-software-and-tools-/mcuxpresso-integrated-development-environment-ide:MCUXpresso-IDE
[MCUXPRESSO_SDK_BUILD_LINK]: (https://mcuxpresso.nxp.com/builder?hw=FRDM-MCXN947&rel=808)