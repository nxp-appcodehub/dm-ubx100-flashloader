#
#   Copyright 2025 NXP
#
#   NXP Proprietary. This software is owned or controlled by NXP and may only be
#   used strictly in accordance with the applicable license terms.  By expressly
#   accepting such terms or by downloading, installing, activating and/or
#   otherwise using the software, you are agreeing that you have read, and that
#   you agree to comply with and are bound by, such license terms.  If you do not
#   agree to be bound by the applicable license terms, then you may not retain,
#   install, activate or otherwise use the software.
#
#
""" Create_H_File_from_HEX_or_Bin.py
 |
 |  H-File Code Generator
 |  ======================
 |
 |  Executing this script in Python will ask for a *.hex file as a source.
 |
 |  This script converts the *.hex file into a "RadioModem_UBX100.h" file.
 |  The generated file contains an array with the contents of the .hex source file.
 |  The file shall be used in the flashloader application.
 |
 |  The script is tested on Python 3.11.
 |  No further Python Libraries needs to be installed.
 |
 |  Incomplete *.hex files are padded with 0x00 in the range 0x0000 to 0x7EFF.
 |  Therefore, the created "RadioModem_UBX100.h" file is always from 0x0000 to 0x7EFF.
 |
 |  3 Byte NXP MDI signatures are calculated and writen into debug folder.
 |
 |  4 Byte CRC are calculated and writen into debug folder.
 |
"""
#
#
#
from __future__ import print_function     # using python3 print format, to be compatible with python2, both should work
#
import sys                                # for path
import os                                 # for path
#
if( sys.version_info > (3, 0) ):
    from tkinter import *                 # for python 3 GUI functions
    from tkinter import filedialog        # Python3 filedialog
    from tkinter import messagebox        # Python3 messagebox
else:
    from Tkinter import *                 # for python 2 GUI functions
    import tkFileDialog as filedialog     # Python2 filedialog
    import tkMessageBox as messagebox     # Python2 messagebox
#endif
#
import array as arr                       # using for buffer
#
import distutils.dir_util                 # for mkdir
#
#
#
#
#
#
# Global Variables
#
#
Glob_DebugDir     = "."              # Where to write the result and the temp files, changed later
Glob_DoDisAss     = True             # Will be set to False, when file does not exist
#
#
# Disassembler info
#
DisassemblerList  = [[4096, 64504, 0, 0, 2, '"ADD Rd, #imm16"'], [4104, 64508, 0, 0, 2, '"ADD @Rd, #imm16"'], [4108, 64508, 0, 0, 2, '"ADD @Rd+, #imm16"'], [4112, 64504, 0, 0, 2, '"ADD Rd, abs16"'], [4120, 64504, 0, 0, 2, '"ADD abs16, Rs"'], [4128, 64496, 0, 0, 2, '"ADD abs12, #imm8"'], [4144, 64496, 0, 0, 2, '"ADD @Rd+offset10, #imm8"'], [4224, 64384, 0, 0, 1, '"ADD Rd, Rs"'], [4352, 64452, 0, 0, 1, '"ADD Rd, @Rs"'], [4356, 64452, 0, 0, 1, '"ADD Rd, @Rs+"'], [4416, 64452, 0, 0, 1, '"ADD @Rd, Rs"'], [4420, 64452, 0, 0, 1, '"ADD @Rd+, Rs"'], [4480, 64388, 0, 0, 1, '"ADD @Rd, #const4[10]"'], [4484, 64388, 0, 0, 1, '"ADD @Rd+, #const4[10]"'], [4608, 64452, 0, 0, 2, '"ADD Rd, @Rs+offset16"'], [4612, 64452, 0, 0, 1, '"ADD Rd, @-Rs"'], [4672, 64452, 0, 0, 2, '"ADD @Rd+offset16, Rs"'], [4676, 64452, 0, 0, 1, '"ADD @-Rd, Rs"'], [4736, 64388, 0, 0, 2, '"ADD @Rd+offset16, #const4[10]"'], [4740, 64388, 0, 0, 1, '"ADD @-Rd, #const4[10]"'], [4864, 64448, 0, 0, 1, '"ADD Rd, @R7+offset3[11]"'], [4928, 64448, 0, 0, 1, '"ADD @R7+offset3[11], Rs"'], [4992, 64448, 0, 0, 1, '"ADD @R7+offset3[11], #imm3"'], [6144, 64504, 0, 0, 2, '"ADDC Rd, #imm16"'], [6152, 64508, 0, 0, 2, '"ADDC @Rd, #imm16"'], [6156, 64508, 0, 0, 2, '"ADDC @Rd+, #imm16"'], [6160, 64504, 0, 0, 2, '"ADDC Rd, abs16"'], [6168, 64504, 0, 0, 2, '"ADDC abs16, Rs"'], [6176, 64496, 0, 0, 2, '"ADDC abs12, #imm8"'], [6192, 64496, 0, 0, 2, '"ADDC @Rd+offset10, #imm8"'], [6208, 64448, 0, 0, 1, '"ADDC Rd, Rs"'], [6272, 64384, 0, 0, 1, '"ADDC Rd, #const4[10]"'], [6400, 64452, 0, 0, 1, '"ADDC Rd, @Rs"'], [6404, 64452, 0, 0, 1, '"ADDC Rd, @Rs+"'], [6464, 64452, 0, 0, 1, '"ADDC @Rd, Rs"'], [6468, 64452, 0, 0, 1, '"ADDC @Rd+, Rs"'], [6528, 64388, 0, 0, 1, '"ADDC @Rd, #const4[10]"'], [6532, 64388, 0, 0, 1, '"ADDC @Rd+, #const4[10]"'], [6656, 64452, 0, 0, 2, '"ADDC Rd, @Rs+offset16"'], [6660, 64452, 0, 0, 1, '"ADDC Rd, @-Rs"'], [6720, 64452, 0, 0, 2, '"ADDC @Rd+offset16, Rs"'], [6724, 64452, 0, 0, 1, '"ADDC @-Rd, Rs"'], [6784, 64388, 0, 0, 2, '"ADDC @Rd+offset16, #const4[10]"'], [6788, 64388, 0, 0, 1, '"ADDC @-Rd, #const4[10]"'], [6912, 64448, 0, 0, 1, '"ADDC Rd, @R7+offset3[11]"'], [6976, 64448, 0, 0, 1, '"ADDC @R7+offset3[11], Rs"'], [7040, 64448, 0, 0, 1, '"ADDC @R7+offset3[11], #imm3"'], [8192, 64504, 0, 0, 2, '"AND Rd, #imm16"'], [8200, 64508, 0, 0, 2, '"AND @Rd, #imm16"'], [8204, 64508, 0, 0, 2, '"AND @Rd+, #imm16"'], [8208, 64504, 0, 0, 2, '"AND Rd, abs16"'], [8216, 64504, 0, 0, 2, '"AND abs16, Rs"'], [8224, 64496, 0, 0, 2, '"AND abs12, #imm8"'], [8240, 64496, 0, 0, 2, '"AND @Rd+offset10, #imm8"'], [8256, 64448, 0, 0, 1, '"AND Rd, Rs"'], [8320, 64384, 0, 0, 1, '"AND Rd, #const4[10]"'], [8448, 64452, 0, 0, 1, '"AND Rd, @Rs"'], [8452, 64452, 0, 0, 1, '"AND Rd, @Rs+"'], [8512, 64452, 0, 0, 1, '"AND @Rd, Rs"'], [8516, 64452, 0, 0, 1, '"AND @Rd+, Rs"'], [8576, 64388, 0, 0, 1, '"AND @Rd, #const4[10]"'], [8580, 64388, 0, 0, 1, '"AND @Rd+, #const4[10]"'], [8704, 64452, 0, 0, 2, '"AND Rd, @Rs+offset16"'], [8708, 64452, 0, 0, 1, '"AND Rd, @-Rs"'], [8768, 64452, 0, 0, 2, '"AND @Rd+offset16, Rs"'], [8772, 64452, 0, 0, 1, '"AND @-Rd, Rs"'], [8832, 64388, 0, 0, 2, '"AND @Rd+offset16, #const4[10]"'], [8836, 64388, 0, 0, 1, '"AND @-Rd, #const4[10]"'], [8960, 64448, 0, 0, 1, '"AND Rd, @R7+offset3[11]"'], [9024, 64448, 0, 0, 1, '"AND @R7+offset3[11], Rs"'], [9088, 64448, 0, 0, 1, '"AND @R7+offset3[11], #imm3"'], [9152, 64504, 0, 248, 2, '"ANDBF Rd, Rs, #width, #position"'], [9168, 64496, 0, 0, 2, '"ANDBF Rd, direct9, #width, #position"'], [9152, 64504, 0, 0, 2, '"ANDBF Rd, @Rs+offset6, #width, #position"'], [14656, 64448, 0, 0, 1, '"ASR Rd, Rs"'], [14720, 64384, 0, 0, 1, '"ASR Rd, #imm4"'], [7105, 65535, 0, 0, 1, '"AUSP"'], [22272, 65280, 0, 0, 1, '"BA offset8"'], [22400, 65535, 0, 0, 2, '"BA abs16"'], [22784, 65280, 0, 0, 1, '"BAE offset8"'], [22912, 65535, 0, 0, 2, '"BAE abs16"'], [22528, 65280, 0, 0, 1, '"BB offset8"'], [22656, 65535, 0, 0, 2, '"BB abs16"'], [22016, 65280, 0, 0, 1, '"BBE offset8"'], [22144, 65535, 0, 0, 2, '"BBE abs16"'], [20480, 65280, 0, 0, 1, '"BEQ offset8"'], [20608, 65535, 0, 0, 2, '"BEQ abs16"'], [9184, 64504, 0, 248, 2, '"BFAND Rd, Rs, #width, #position"'], [9192, 64504, 0, 0, 2, '"BFAND Rd, #imm8, #width, #position"'], [9160, 64508, 0, 0, 2, '"BFAND @Rd, #imm8, #width, #position"'], [9200, 64496, 0, 0, 2, '"BFAND direct9, Rs, #width, #position"'], [9184, 64504, 0, 0, 2, '"BFAND @Rd+offset6, Rs, #width, #position"'], [27616, 64504, 0, 248, 2, '"BFMOV Rd, Rs, #width, #position"'], [27624, 64504, 0, 0, 2, '"BFMOV Rd, #imm8, #width, #position"'], [27592, 64508, 0, 0, 2, '"BFMOV @Rd, #imm8, #width, #position"'], [27632, 64496, 0, 0, 2, '"BFMOV direct9, Rs, #width, #position"'], [27616, 64504, 0, 0, 2, '"BFMOV @Rd+offset6, Rs, #width, #position"'], [11232, 64504, 0, 248, 2, '"BFOR Rd, Rs, #width, #position"'], [11240, 64504, 0, 0, 2, '"BFOR Rd, #imm8, #width, #position"'], [11208, 64508, 0, 0, 2, '"BFOR @Rd, #imm8, #width, #position"'], [11248, 64496, 0, 0, 2, '"BFOR direct9, Rs, #width, #position"'], [11232, 64504, 0, 0, 2, '"BFOR @Rd+offset6, Rs, #width, #position"'], [13280, 64504, 0, 248, 2, '"BFXOR Rd, Rs, #width, #position"'], [13288, 64504, 0, 0, 2, '"BFXOR Rd, #imm8, #width, #position"'], [13296, 64496, 0, 0, 2, '"BFXOR direct9, Rs, #width, #position"'], [13256, 64508, 0, 0, 2, '"BFXOR @Rd, #imm8, #width, #position"'], [13296, 64496, 0, 0, 2, '"BFXOR direct9, Rs, #width, #position"'], [13280, 64504, 0, 0, 2, '"BFXOR @Rd+offset6, Rs, #width, #position"'], [21248, 65280, 0, 0, 1, '"BG offset8"'], [21376, 65535, 0, 0, 2, '"BG abs16"'], [21760, 65280, 0, 0, 1, '"BGE offset8"'], [21888, 65535, 0, 0, 2, '"BGE abs16"'], [21504, 65280, 0, 0, 1, '"BL offset8"'], [21632, 65535, 0, 0, 2, '"BL abs16"'], [20992, 65280, 0, 0, 1, '"BLE offset8"'], [21120, 65535, 0, 0, 2, '"BLE abs16"'], [23552, 65280, 0, 0, 1, '"BN offset8"'], [23680, 65535, 0, 0, 2, '"BN abs16"'], [20736, 65280, 0, 0, 1, '"BNE offset8"'], [20864, 65535, 0, 0, 2, '"BNE abs16"'], [23296, 65280, 0, 0, 1, '"BO offset8"'], [23424, 65535, 0, 0, 2, '"BO abs16"'], [23808, 65280, 0, 0, 1, '"BP offset8"'], [23936, 65535, 0, 0, 2, '"BP abs16"'], [23040, 65280, 0, 0, 1, '"BRA offset8"'], [23168, 65535, 0, 0, 2, '"BRA abs16"'], [2000, 65528, 0, 0, 1, '"CALL Rs     (call subroutine through register)"'], [32768, 49152, 0, 0, 1, '"CALL abs14     (call subroutine within current 16 KWord segment)"'], [4032, 65535, 0, 0, 2, '"CALL abs16     (call subroutine within full 64 KWord address space)"'], [18432, 65024, 0, 0, 2, '"CBEQ direct9, #imm8, offset8"'], [18944, 65024, 0, 0, 2, '"CBNE direct9, #imm8, offset8"'], [16384, 64504, 0, 0, 2, '"CMP Rd, #imm16"'], [16392, 64508, 0, 0, 2, '"CMP @Rd, #imm16"'], [16396, 64508, 0, 0, 2, '"CMP @Rd+, #imm16"'], [16400, 64504, 0, 0, 2, '"CMP Rd, abs16"'], [16408, 64504, 0, 0, 2, '"CMP abs16, Rs"'], [16416, 64496, 0, 0, 2, '"CMP abs12, #imm8"'], [16432, 64496, 0, 0, 2, '"CMP @Rd+offset10, #imm8"'], [16448, 64448, 0, 0, 1, '"CMP Rd, Rs"'], [16512, 64384, 0, 0, 1, '"CMP Rd, #const4[10]"'], [16640, 64452, 0, 0, 1, '"CMP Rd, @Rs"'], [16644, 64452, 0, 0, 1, '"CMP Rd, @Rs+"'], [16704, 64452, 0, 0, 1, '"CMP @Rd, Rs"'], [16708, 64452, 0, 0, 1, '"CMP @Rd+, Rs"'], [16768, 64388, 0, 0, 1, '"CMP @Rd, #const4[10]"'], [16772, 64388, 0, 0, 1, '"CMP @Rd+, #const4[10]"'], [16896, 64452, 0, 0, 2, '"CMP Rd, @Rs+offset16"'], [16900, 64452, 0, 0, 1, '"CMP Rd, @-Rs"'], [16960, 64452, 0, 0, 2, '"CMP @Rd+offset16, Rs"'], [16964, 64452, 0, 0, 1, '"CMP @-Rd, Rs"'], [17024, 64388, 0, 0, 2, '"CMP @Rd+offset16, #const4[10]"'], [17028, 64388, 0, 0, 1, '"CMP @-Rd, #const4[10]"'], [17152, 64448, 0, 0, 1, '"CMP Rd, @R7+offset3[11]"'], [17216, 64448, 0, 0, 1, '"CMP @R7+offset3[11], Rs"'], [17280, 64448, 0, 0, 1, '"CMP @R7+offset3[11], #imm3"'], [29440, 64504, 0, 0, 2, '"DIVS Rd, #imm16"'], [29456, 64504, 0, 0, 2, '"DIVS Rd, abs16"'], [29504, 64448, 0, 0, 1, '"DIVS Rd, Rs"'], [29568, 64452, 0, 0, 1, '"DIVS Rd, @Rs"'], [29572, 64452, 0, 0, 2, '"DIVS Rd, @Rs+offset16"'], [29632, 64448, 0, 0, 1, '"DIVS Rd, @R7+offset3"'], [29184, 64504, 0, 0, 2, '"DIVU Rd, #imm16"'], [29200, 64504, 0, 0, 2, '"DIVU Rd, abs16"'], [29248, 64448, 0, 0, 1, '"DIVU Rd, Rs"'], [29312, 64452, 0, 0, 1, '"DIVU Rd, @Rs"'], [29316, 64452, 0, 0, 2, '"DIVU Rd, @Rs+offset16"'], [29376, 64448, 0, 0, 1, '"DIVU Rd, @R7+offset3"'], [7136, 65528, 0, 0, 1, '"GIL Rd"'], [7110, 65535, 0, 0, 1, '"IDLE"'], [976, 65528, 0, 0, 1, '"JMP Rs"'], [6080, 65472, 0, 0, 2, '"LEA Rd, @Rs+offset16"'], [26624, 64504, 0, 0, 2, '"MOV Rd, #imm16"'], [26632, 64508, 0, 0, 2, '"MOV @Rd, #imm16"'], [26636, 64508, 0, 0, 2, '"MOV @Rd+, #imm16"'], [26640, 64504, 0, 0, 2, '"MOV Rd, abs16"'], [49152, 49160, 0, 0, 1, '"MOV Rd, direct9"'], [26648, 64504, 0, 0, 2, '"MOV abs16, Rs"'], [49160, 49160, 0, 0, 1, '"MOV direct9, Rs"'], [26656, 64496, 0, 0, 2, '"MOV abs12, #imm8"'], [26672, 64496, 0, 0, 2, '"MOV @Rd+offset10, #imm8"'], [26688, 64448, 0, 0, 1, '"MOV Rd, Rs"'], [26752, 64384, 0, 0, 1, '"MOV Rd, #const4[10]"'], [26880, 64452, 0, 0, 1, '"MOV Rd, @Rs"'], [26884, 64452, 0, 0, 1, '"MOV Rd, @Rs+"'], [26944, 64452, 0, 0, 1, '"MOV @Rd, Rs"'], [26948, 64452, 0, 0, 1, '"MOV @Rd+, Rs"'], [27008, 64388, 0, 0, 1, '"MOV @Rd, #const4[10]"'], [27012, 64388, 0, 0, 1, '"MOV @Rd+, #const4[10]"'], [27136, 64452, 0, 0, 2, '"MOV Rd, @Rs+offset16"'], [27140, 64452, 0, 0, 1, '"MOV Rd, @-Rs"'], [27200, 64452, 0, 0, 2, '"MOV @Rd+offset16, Rs"'], [27204, 64452, 0, 0, 1, '"MOV @-Rd, Rs"'], [27264, 64388, 0, 0, 2, '"MOV @Rd+offset16, #const4[10]"'], [27268, 64388, 0, 0, 1, '"MOV @-Rd, #const4[10]"'], [27392, 64448, 0, 0, 1, '"MOV Rd, @R7+offset3[11]"'], [27456, 64448, 0, 0, 1, '"MOV @R7+offset3[11], Rs"'], [27520, 64448, 0, 0, 1, '"MOV @R7+offset3[11], #imm3"'], [27584, 64504, 0, 248, 2, '"MOVBF Rd, Rs, #width, #position"'], [27600, 64496, 0, 0, 2, '"MOVBF Rd, direct9, #width, #position"'], [25536, 64504, 0, 248, 2, '"MOVSBF Rd, Rs, #width, #position"'], [25552, 64496, 0, 0, 2, '"MOVSBF Rd, direct9, #width, #position"'], [25536, 64504, 0, 0, 2, '"MOVSBF Rd, @Rs+offset6, #width, #position"'], [28928, 64504, 0, 0, 2, '"MULS Rd, #imm16"'], [28944, 64504, 0, 0, 2, '"MULS Rd, abs16"'], [28992, 64448, 0, 0, 1, '"MULS Rd, Rs"'], [29056, 64452, 0, 0, 1, '"MULS Rd, @Rs"'], [29060, 64452, 0, 0, 2, '"MULS Rd, @Rs+offset16"'], [29120, 64448, 0, 0, 1, '"MULS Rd, @R7+offset3"'], [28672, 64504, 0, 0, 2, '"MULU Rd, #imm16"'], [28688, 64504, 0, 0, 2, '"MULU Rd, abs16"'], [28736, 64448, 0, 0, 1, '"MULU Rd, Rs"'], [28800, 64452, 0, 0, 1, '"MULU Rd, @Rs"'], [28804, 64452, 0, 0, 2, '"MULU Rd, @Rs+offset16"'], [28864, 64448, 0, 0, 1, '"MULU Rd, @R7+offset3"'], [960, 64504, 0, 0, 1, '"NEG Rd"'], [10240, 64504, 0, 0, 2, '"OR Rd, #imm16"'], [10248, 64508, 0, 0, 2, '"OR @Rd, #imm16"'], [10252, 64508, 0, 0, 2, '"OR @Rd+, #imm16"'], [10256, 64504, 0, 0, 2, '"OR Rd, abs16"'], [10264, 64504, 0, 0, 2, '"OR abs16, Rs"'], [10272, 64496, 0, 0, 2, '"OR abs12, #imm8"'], [10288, 64496, 0, 0, 2, '"OR @Rd+offset10, #imm8"'], [10304, 64448, 0, 0, 1, '"OR Rd, Rs"'], [10368, 64384, 0, 0, 1, '"OR Rd, #const4[10]"'], [10496, 64452, 0, 0, 1, '"OR Rd, @Rs"'], [10500, 64452, 0, 0, 1, '"OR Rd, @Rs+"'], [10560, 64452, 0, 0, 1, '"OR @Rd, Rs"'], [10564, 64452, 0, 0, 1, '"OR @Rd+, Rs"'], [10624, 64388, 0, 0, 1, '"OR @Rd, #const4[10]"'], [10628, 64388, 0, 0, 1, '"OR @Rd+, #const4[10]"'], [10752, 64452, 0, 0, 2, '"OR Rd, @Rs+offset16"'], [10756, 64452, 0, 0, 1, '"OR Rd, @-Rs"'], [10816, 64452, 0, 0, 2, '"OR @Rd+offset16, Rs"'], [10820, 64452, 0, 0, 1, '"OR @-Rd, Rs"'], [10880, 64388, 0, 0, 2, '"OR @Rd+offset16, #const4[10]"'], [10884, 64388, 0, 0, 1, '"OR @-Rd, #const4[10]"'], [11008, 64448, 0, 0, 1, '"OR Rd, @R7+offset3[11]"'], [11072, 64448, 0, 0, 1, '"OR @R7+offset3[11], Rs"'], [11136, 64448, 0, 0, 1, '"OR @R7+offset3[11], #imm3"'], [11200, 64504, 0, 248, 2, '"ORBF Rd, Rs, #width, #position"'], [11216, 64496, 0, 0, 2, '"ORBF Rd, direct9, #width, #position"'], [11200, 64504, 0, 0, 2, '"ORBF Rd, @Rs+offset6, #width, #position"'], [24064, 65408, 0, 0, 1, '"POP Rlist"'], [24320, 65408, 0, 0, 1, '"PUSH Rlist"'], [7108, 65535, 0, 0, 1, '"RET"'], [7109, 65535, 0, 0, 1, '"RETI"'], [31296, 64448, 0, 0, 1, '"RLC Rd, Rs"'], [31360, 64384, 0, 0, 1, '"RLC Rd, #imm4"'], [14912, 64448, 0, 0, 1, '"RRC Rd, Rs"'], [14976, 64384, 0, 0, 1, '"RRC Rd, #imm4"'], [30784, 64448, 0, 0, 1, '"SHL Rd, Rs"'], [30848, 64384, 0, 0, 1, '"SHL Rd, #imm4"'], [14400, 64448, 0, 0, 1, '"SHR Rd, Rs"'], [14464, 64384, 0, 0, 1, '"SHR Rd, #imm4"'], [7120, 65520, 0, 0, 1, '"SIL #imm4"'], [7112, 65528, 0, 0, 1, '"SIL Rs"'], [0, 64504, 0, 0, 2, '"SUB Rd, #imm16"'], [8, 64508, 0, 0, 2, '"SUB @Rd, #imm16"'], [12, 64508, 0, 0, 2, '"SUB @Rd+, #imm16"'], [16, 64504, 0, 0, 2, '"SUB Rd, abs16"'], [24, 64504, 0, 0, 2, '"SUB abs16, Rs"'], [32, 64496, 0, 0, 2, '"SUB abs12, #imm8"'], [48, 64496, 0, 0, 2, '"SUB @Rd+offset10, #imm8"'], [64, 64448, 0, 0, 1, '"SUB Rd, Rs"'], [128, 64384, 0, 0, 1, '"SUB Rd, #const4[10]"'], [256, 64452, 0, 0, 1, '"SUB Rd, @Rs"'], [260, 64452, 0, 0, 1, '"SUB Rd, @Rs+"'], [320, 64452, 0, 0, 1, '"SUB @Rd, Rs"'], [324, 64452, 0, 0, 1, '"SUB @Rd+, Rs"'], [384, 64388, 0, 0, 1, '"SUB @Rd, #const4[10]"'], [388, 64388, 0, 0, 1, '"SUB @Rd+, #const4[10]"'], [512, 64452, 0, 0, 2, '"SUB Rd, @Rs+offset16"'], [516, 64452, 0, 0, 1, '"SUB Rd, @-Rs"'], [576, 64452, 0, 0, 2, '"SUB @Rd+offset16, Rs"'], [580, 64452, 0, 0, 1, '"SUB @-Rd, Rs"'], [640, 64388, 0, 0, 2, '"SUB @Rd+offset16, #const4[10]"'], [644, 64388, 0, 0, 1, '"SUB @-Rd, #const4[10]"'], [768, 64448, 0, 0, 1, '"SUB Rd, @R7+offset3[11]"'], [832, 64448, 0, 0, 1, '"SUB @R7+offset3[11], Rs"'], [896, 64448, 0, 0, 1, '"SUB @R7+offset3[11], #imm3"'], [2048, 64504, 0, 0, 2, '"SUBB Rd, #imm16"'], [2056, 64508, 0, 0, 2, '"SUBB @Rd, #imm16"'], [2060, 64508, 0, 0, 2, '"SUBB @Rd+, #imm16"'], [2064, 64504, 0, 0, 2, '"SUBB Rd, abs16"'], [2072, 64504, 0, 0, 2, '"SUBB abs16, Rs"'], [2080, 64496, 0, 0, 2, '"SUBB abs12, #imm8"'], [2096, 64496, 0, 0, 2, '"SUBB @Rd+offset10, #imm8"'], [2112, 64448, 0, 0, 1, '"SUBB Rd, Rs"'], [2176, 64384, 0, 0, 1, '"SUBB Rd, #const4[10]"'], [2304, 64452, 0, 0, 1, '"SUBB Rd, @Rs"'], [2308, 64452, 0, 0, 1, '"SUBB Rd, @Rs+"'], [2368, 64452, 0, 0, 1, '"SUBB @Rd, Rs"'], [2372, 64452, 0, 0, 1, '"SUBB @Rd+, Rs"'], [2432, 64388, 0, 0, 1, '"SUBB @Rd, #const4[10]"'], [2436, 64388, 0, 0, 1, '"SUBB @Rd+, #const4[10]"'], [2560, 64452, 0, 0, 2, '"SUBB Rd, @Rs+offset16"'], [2564, 64452, 0, 0, 1, '"SUBB Rd, @-Rs"'], [2624, 64452, 0, 0, 2, '"SUBB @Rd+offset16, Rs"'], [2628, 64452, 0, 0, 1, '"SUBB @-Rd, Rs"'], [2688, 64388, 0, 0, 2, '"SUBB @Rd+offset16, #const4[10]"'], [2692, 64388, 0, 0, 1, '"SUBB @-Rd, #const4[10]"'], [2816, 64448, 0, 0, 1, '"SUBB Rd, @R7+offset3[11]"'], [2880, 64448, 0, 0, 1, '"SUBB @R7+offset3[11], Rs"'], [2944, 64448, 0, 0, 1, '"SUBB @R7+offset3[11], #imm3"'], [968, 64504, 0, 0, 1, '"SXT Rd"'], [3009, 65473, 0, 0, 1, '"SYS #imm5"'], [19456, 65024, 0, 0, 2, '"TBEQ direct9, #imm8, offset8"'], [19968, 65024, 0, 0, 2, '"TBNE direct9, #imm8, offset8"'], [24576, 64504, 0, 0, 2, '"TST destination, source"'], [24584, 64508, 0, 0, 2, '"TST @Rd, #imm16"'], [24588, 64508, 0, 0, 2, '"TST @Rd+, #imm16"'], [24592, 64504, 0, 0, 2, '"TST Rd, abs16"'], [24600, 64504, 0, 0, 2, '"TST abs16, Rs"'], [24608, 64496, 0, 0, 2, '"TST abs12, #imm8"'], [24624, 64496, 0, 0, 2, '"TST @Rd+offset10, #imm8"'], [24640, 64448, 0, 0, 1, '"TST Rd, Rs"'], [24704, 64384, 0, 0, 1, '"TST Rd, #const4[10]"'], [24832, 64452, 0, 0, 1, '"TST Rd, @Rs"'], [24836, 64452, 0, 0, 1, '"TST Rd, @Rs+"'], [24896, 64452, 0, 0, 1, '"TST @Rd, Rs"'], [24900, 64452, 0, 0, 1, '"TST @Rd+, Rs"'], [24960, 64388, 0, 0, 1, '"TST @Rd, #const4[10]"'], [24964, 64388, 0, 0, 1, '"TST @Rd+, #const4[10]"'], [25088, 64452, 0, 0, 2, '"TST Rd, @Rs+offset16"'], [25092, 64452, 0, 0, 1, '"TST Rd, @-Rs"'], [25152, 64452, 0, 0, 2, '"TST @Rd+offset16, Rs"'], [25156, 64452, 0, 0, 1, '"TST @-Rd, Rs"'], [25216, 64388, 0, 0, 2, '"TST @Rd+offset16, #const4[10]"'], [25220, 64388, 0, 0, 1, '"TST @-Rd, #const4[10]"'], [25344, 64448, 0, 0, 1, '"TST Rd, @R7+offset3[11]"'], [25408, 64448, 0, 0, 1, '"TST @R7+offset3[11], Rs"'], [25472, 64448, 0, 0, 1, '"TST @R7+offset3[11], #imm3"'], [3008, 65473, 0, 0, 1, '"USR #imm5"'], [14336, 65535, 0, 0, 1, '"VER"'], [12288, 64504, 0, 0, 2, '"XOR Rd, #imm16"'], [12296, 64508, 0, 0, 2, '"XOR @Rd, #imm16"'], [12300, 64508, 0, 0, 2, '"XOR @Rd+, #imm16"'], [12304, 64504, 0, 0, 2, '"XOR Rd, abs16"'], [12312, 64504, 0, 0, 2, '"XOR abs16, Rs"'], [12320, 64496, 0, 0, 2, '"XOR abs12, #imm8"'], [12336, 64496, 0, 0, 2, '"XOR @Rd+offset10, #imm8"'], [12352, 64448, 0, 0, 1, '"XOR Rd, Rs"'], [12416, 64384, 0, 0, 1, '"XOR Rd, #const4[10]"'], [12544, 64452, 0, 0, 1, '"XOR Rd, @Rs"'], [12548, 64452, 0, 0, 1, '"XOR Rd, @Rs+"'], [12608, 64452, 0, 0, 1, '"XOR @Rd, Rs"'], [12612, 64452, 0, 0, 1, '"XOR @Rd+, Rs"'], [12672, 64388, 0, 0, 1, '"XOR @Rd, #const4[10]"'], [12676, 64388, 0, 0, 1, '"XOR @Rd+, #const4[10]"'], [12800, 64452, 0, 0, 2, '"XOR Rd, @Rs+offset16"'], [12804, 64452, 0, 0, 1, '"XOR Rd, @-Rs"'], [12864, 64452, 0, 0, 2, '"XOR @Rd+offset16, Rs"'], [12868, 64452, 0, 0, 1, '"XOR @-Rd, Rs"'], [12928, 64388, 0, 0, 2, '"XOR @Rd+offset16, #const4[10]"'], [12932, 64388, 0, 0, 1, '"XOR @-Rd, #const4[10]"'], [13056, 64448, 0, 0, 1, '"XOR Rd, @R7+offset3[11]"'], [13120, 64448, 0, 0, 1, '"XOR @R7+offset3[11], Rs"'], [13184, 64448, 0, 0, 1, '"XOR @R7+offset3[11], #imm3"'], [11200, 64504, 0, 248, 2, '"XORBF Rd, Rs, #width, #position"'], [11216, 64496, 0, 0, 2, '"XORBF Rd, direct9, #width, #position"'], [13248, 64504, 0, 0, 2, '"XORBF Rd, @Rs+offset6, #width, #position"']]
#
#
# Search for jump instructions
#
CommandsDict      = {
    0x6840 : "NOP",
    0x5a80 : "JUMP",
    0x9C80 : "BN abs16",
    0x9180 : "BNE abs16",
    0x9B80 : "BO abs16",
    0x9D80 : "BP abs16",
    0x9A80 : "BRA abs16",
    0x0FC0 : "CALL abs16",
    0x1BC6 : "IDLE",
    0x1BC4 : "RET",
    0x1BC5 : "RETI",
    0x3800 : "VER"
}
#
#
#
#
#
#
IntelHexRecordTypes = {
    0: 'Data',
    1: 'End of File',
    2: 'Extended Segment Address',
    3: 'Start Segment Address',
    4: 'Extended Linear Address',
    5: 'Start Linear Address',
}    
#
#
#
#
#      __                          _     _
#     / _|  _   _   _ __     ___  | |_  (_)   ___    _ __    ___
#    | |_  | | | | | '_ \   / __| | __| | |  / _ \  | '_ \  / __|
#    |  _| | |_| | | | | | | (__  | |_  | | | (_) | | | | | \__ \
#    |_|    \__,_| |_| |_|  \___|  \__| |_|  \___/  |_| |_| |___/
#
#
#
#
#  
def Show_Result_and_Exit():
    #
    message  = "The Script was successfully completed\n\n"
    message += "The Header File is created\n\n"
    message += "Further results can be found in directory \n\n   {}".format( Glob_DebugDir )
    #
    print( "" )
    print( message )
    print( "" )
    #
    #
    messagebox.showinfo( title="Info", message=message )
    #
    #
    input( "Enter for Quit" )
    #
    # Exit Python
    #
    print( "" )
    print("---Exit")
    print( "" )
    #
    sys.exit()
    #
#enddef
#  
#  
def Error_and_Exit( ErrorText ):
    #
    message  = "The Script stopped with an Error\n\n"
    message += "Following Error Occured \n\n   {}".format( ErrorText )
    #
    print( "" )
    print( message )
    print( "" )
    #
    #
    messagebox.showerror( title="Error", message=message )
    #
    #
    input( "Enter for Quit" )
    #
    # Exit Python
    #
    print( "" )
    print("---Exit")
    print( "" )
    #
    sys.exit()
    #
#enddef
#  
#  
#
#  
#  
#  
#   ____  _             ____      _      
#  / ___|(_) __ _      / ___|__ _| | ___ 
#  \___ \| |/ _` |    | |   / _` | |/ __|
#   ___) | | (_| |_   | |__| (_| | | (__ 
#  |____/|_|\__, (_)   \____\__,_|_|\___|
#           |___/                        
#  
#
#  Signatur Calc
#
#
# @brief The secret GALOIS(16) polynomial used for EROM/ROM signature calculation and compensation.
#
#
#  @brief The signature calculation.
#  @ This was the genric C implementation.
#  @param WordBuffer      ... Buffer containing all the Words 
#  @param StartWordAdr    ... First Word Address
#  @param EndWordAdr      ... Last Word Address
#  @param StartSign       ... the intial signature, usually 0x0000
#  @return                ... returns the calculated signature in bits 0...23
# 
#
def SignatureCalc( WordBuffer, StartWordAdr, EndWordAdr, StartSign ):  
  #
  SignatureCalcLogFile = Glob_DebugDir + "Signature_Calc_0x{:04X}_0x{:04X}.log".format( StartWordAdr, EndWordAdr )
  #
  flog = open( SignatureCalcLogFile, 'wt' )
  #
  flog.write( "Adr  = L Mask Data nXOr   Shft  Sig>1  Sig^S\n" ) 
  #            5A80 = 0 0000 5A80 5A80 5A8000 000000 5A8000
  #
  flog.write( "                                      {:06X}\n".format( StartSign ) ) 
  #
  SIG_COMPENSATION_POLYNOMIAL = int(0xD800)
  #
  #
  # mask out. Use only the 3 last bytes
  #
  StartSign = StartSign & int( 0xFFFFFF )      
  #
  for i in range( StartWordAdr, EndWordAdr+1 ):
    #
    #
    # log Address
    #
    flog.write( "{:04X} = ".format( i ) )
    #
    #
    # check lowest bit of previous Signature
    #
    LowBit = StartSign & int( 0x1 )
    #
    if 0 == LowBit:
       nMask = 0 
       flog.write( "0 " ) 
    else:
       nMask = SIG_COMPENSATION_POLYNOMIAL 
       flog.write( "1 " ) 
    #endif
    #
    #
    # log mask
    #
    flog.write( "{:04X} ".format( nMask ) ) 
    #
    #
    # log current data
    #    
    flog.write( "{:04X} ".format( WordBuffer[i] ) ) 
    #
    #
    #
    # calc startsign step by step
    #
    #
    nXOr = WordBuffer[i] ^ nMask            # XOR
    #
    flog.write( "{:04X} ".format( nXOr ) ) 
    #
    #
    #
    Shft = nXOr <<8                         # Shift up
    #
    flog.write( "{:06X} ".format( Shft ) ) 
    #
    #
    #
    StartSign >>= 1                         # shift to right
    #
    flog.write( "{:06X} ".format( StartSign ) ) 
    #
    #
    #
    StartSign ^= Shft                       # XOR
    #
    flog.write( "{:06X}\n".format( StartSign ) ) 
    #
    #
    #   
  #endfor
  #  
  #
  #
  flog.write( "\n" ) 
  #
  #
  flog.write( "SignatureCalc = 0x{:08X}\n".format( StartSign ) ) 
  #
  #
  flog.write( "Stop log\n" ) 
  #
  flog.close()
  #
  #
  return StartSign
  #
#enddef
#
#
#
#
#
#
def Calculate_Signature_from_Buffer( Buffer_U16, Filename ):
    #
    #
    SignatureFile = Glob_DebugDir + Filename 
    #
    f = open( SignatureFile, 'wt' )
    #
    #
    #
    Info           = "RCI_SIG 0 : MDI Sig2" 
    StartWordAdr   = 0x0000
    EndWordAdr     = 0x3F60-1
    StartSign_U32  = int(0x0000)
    #
    Signature_U32  = SignatureCalc( Buffer_U16, StartWordAdr, EndWordAdr, StartSign_U32 )    # As Long
    #
    print( "" )
    #
    #
    txt = "Signature {:25s}  WordAdr 0x{:04X} .. 0x{:04X}  ByteAdr 0x{:04X} .. 0x{:04X} (0x{:04X}) = 0x{:08X}".format( Info, StartWordAdr, EndWordAdr, StartWordAdr*2, EndWordAdr*2+1, StartSign_U32, Signature_U32 ) 
    #
    print( txt )
    #
    f.write( txt + "\n" ) 
    #
    #
    #
    Info           = "RCI_SIG 4 : RCI Code" 
    StartWordAdr   = 0x0000
    EndWordAdr     = 0x3800-1
    StartSign_U32  = int(0x0000)
    #
    Signature_U32  = SignatureCalc( Buffer_U16, StartWordAdr, EndWordAdr, StartSign_U32 )    # As Long
    #
    print( "" )
    #
    #
    txt = "Signature {:25s}  WordAdr 0x{:04X} .. 0x{:04X}  ByteAdr 0x{:04X} .. 0x{:04X} (0x{:04X}) = 0x{:08X}".format( Info, StartWordAdr, EndWordAdr, StartWordAdr*2, EndWordAdr*2+1, StartSign_U32, Signature_U32 ) 
    #
    print( txt )
    #
    f.write( txt + "\n" ) 
    #
    #
    #
    Info           = "RCI_SIG 5 : RCI Conf" 
    StartWordAdr   = 0x3800
    EndWordAdr     = 0x3F60-1
    StartSign_U32  = int(0x0000)
    #
    Signature_U32  = SignatureCalc( Buffer_U16, StartWordAdr, EndWordAdr, StartSign_U32 )    # As Long
    #
    print( "" )
    #
    #
    txt = "Signature {:25s}  WordAdr 0x{:04X} .. 0x{:04X}  ByteAdr 0x{:04X} .. 0x{:04X} (0x{:04X}) = 0x{:08X}".format( Info, StartWordAdr, EndWordAdr, StartWordAdr*2, EndWordAdr*2+1, StartSign_U32, Signature_U32 ) 
    #
    print( txt )
    #
    f.write( txt + "\n" ) 
    #
    #
    #
    Info           = "RCI_SIG 1 : MDI Sig4" 
    StartWordAdr   = 0x3F60
    EndWordAdr     = 0x3F80-1
    StartSign_U32  = int(0x0000)
    #
    Signature_U32  = SignatureCalc( Buffer_U16, StartWordAdr, EndWordAdr, StartSign_U32 )    # As Long
    #
    print( "" )
    #
    #
    txt = "Signature {:25s}  WordAdr 0x{:04X} .. 0x{:04X}  ByteAdr 0x{:04X} .. 0x{:04X} (0x{:04X}) = 0x{:08X}".format( Info, StartWordAdr, EndWordAdr, StartWordAdr*2, EndWordAdr*2+1, StartSign_U32, Signature_U32 ) 
    #
    print( txt )
    #
    f.write( txt + "\n" ) 
    #
    #
    #
    print( "" )
    #
    '''
    Signature RCI_SIG 0 : MDI Sig2,  RCI Code+Data   0x0000 .. 0x3F60 = 0x007DA6C5
    Signature RCI_SIG 1 : MDI Sig4,  Customer        0x3F60 .. 0x3F80 = 0x00D8003B
    Signature RCI_SIG 2 : MDI Sig6,  NXP Trim        0x3F80 .. 0x3FE0 = 0x00000000
    Signature RCI_SIG 3 : MDI Sig10, NXP Trim        0x3FE0 .. 0x4000 = 0x00000000
    Signature RCI_SIG 4 : RCI Code                   0x0000 .. 0x3800 = 0x0077FF55
    Signature RCI_SIG 5 : RCI Data                   0x3800 .. 0x3F60 = 0x00FF6268
    Signature RCI_SIG 6 : RCI Data +                 0x3800 .. 0x3F80 = 0x00F158F2
    Signature RCI_SIG 7 : MDI SIG8, Full EROM        0x0000 .. 0x4000 = 0x00D17FFB
    Last written Address  =  0x7EFF[byte)  0x3F7F[word) 
    '''
    #
    f.close()
    #
#endef
#
#
#
#
#
#
#
#    
#
# Calc CRC32, mode CRC-32_BZIP2 (inverted output) or CRC-32_MPEG-2(non inverted output)
#
#
POLYNOM = 0x04c11db7
#
def crc32( msg ):
    #
    crc = 0xffffffff                                # start value
    #
    for b in msg:
        #
        crc ^= b << 24
        #
        crc &= 0xffffffff                           # mask out overlapping
        #
        for _ in range( 8 ):
            #
            if crc & 0x80000000:
                crc = (crc << 1) ^ POLYNOM
            else:
                crc = (crc << 1) 
            #
            crc &= 0xffffffff                       # mask out overlapping
            #
        #
    #
    return crc ^ 0xffffffff                         # invert the output
    #
#
#
#
#
#    
#
# Calc CRC
#
def Calc_CRC( NumArray ):
    #
    #
    CRC   = 0
    #
    for Byte in NumArray:      
        CRC += Byte
    #endfor
    #
    CRC &= 0xFF     # mask out only the lower Byte
    CRC ^= 0xFF     # Invert all bits
    CRC += 1        # add 1 to get two's complement
    CRC &= 0xFF     # again mask out (else, in case of 0xFF + 1 it would give 0x100)
    #
    #
    return CRC
    #
#enddef
#
#
#
#
def Calculate_Sig32_from_Buffer( Buffer_U16, Filename ):
    #
    ByteBuffer  = arr.array( 'B', [] )
    #
    count = 0
    #
    for Word in Buffer_U16:
        #
        value0 = Word & 0xFF
        count +=1
        #
        value1 = Word >> 8
        count +=1
        #
        ByteBuffer.append( value0 )
        ByteBuffer.append( value1 )
        #
    #
    print( count )
    #
    #
    CRC32File = Glob_DebugDir + Filename 
    #
    fcrc = open( CRC32File, 'wt' )
    #
    #
    #
    PHSCA_RADIOMODEM_FLASH_PAGE_SIZE = 64    # one page
    #
    #
    #
    crc0Adr1 = (   0 * PHSCA_RADIOMODEM_FLASH_PAGE_SIZE )
    crc0Adr2 = (   1 * PHSCA_RADIOMODEM_FLASH_PAGE_SIZE ) - 1
    #
    #
    crc1Adr1 = (   0 * PHSCA_RADIOMODEM_FLASH_PAGE_SIZE )
    crc1Adr2 = ( 506 * PHSCA_RADIOMODEM_FLASH_PAGE_SIZE ) - 1
    #
    InData1  = ByteBuffer[crc1Adr1:crc1Adr2+1]
    crc32_1  = crc32( InData1 )
    txt1     = "CRC32 Firmware     WordAdr 0x{:04X} .. 0x{:04X}  ByteAdr 0x{:04X} .. 0x{:04X}  = 0x{:08X}  0b{:032b}".format( int(crc1Adr1/2), int(crc1Adr2/2), crc1Adr1, crc1Adr2, crc32_1, crc32_1 ) 
    print( txt1 )
    fcrc.write( txt1 + "\n" ) 
    #
    #
    #
    #
    crc2Adr1 = ( 507 * PHSCA_RADIOMODEM_FLASH_PAGE_SIZE )
    crc2Adr2 = ( 508 * PHSCA_RADIOMODEM_FLASH_PAGE_SIZE ) - 1
    #
    InData2  = ByteBuffer[crc2Adr1:crc2Adr2+1]    
    crc32_2  = crc32( InData2 )
    txt2     = "CRC32 Credentials  WordAdr 0x{:04X} .. 0x{:04X}  ByteAdr 0x{:04X} .. 0x{:04X}  = 0x{:08X}  0b{:032b}".format( int(crc2Adr1/2), int(crc2Adr2/2), crc2Adr1, crc2Adr2, crc32_2, crc32_2 ) 
    print( txt2 )
    fcrc.write( txt2 + "\n" ) 
    #
    fcrc.close()
    #
    #
    #
    #
#endef
#
#
#
#
#
#   _   _   _____  __  __
#  | | | | | ____| \ \/ /
#  | |_| | |  _|    \  /
#  |  _  | | |___   /  \
#  |_| |_| |_____| /_/\_\
#
#
#
# Array to String 
#
def Array_to_String( NumArray ):
    #
    String = ""
    #
    for Byte in NumArray:
        String += "{:02X}".format( Byte ) 
    #endfor
    #
    return String
    #
#enddef
#
#
#    
#
# String to Array
#
def String_to_Array( String ):
    #
    if String[0] == ":":
       String = String[1:]     # remove first Byte if it is ":"
    #endif
    #
    Length = len( String )
    #
    if 1 == ( Length % 2 ):
        print( "" )
        print( "Stop Parser" )   
        print( "String lenght must be even" )
        print( "Len  : {}".format( Length ) )   
        print( "Line : {}".format( String ) )   
        print( "" )
        #
        Show_Result_and_Exit()
        #
    #endif    
    #
    #
    # create Byte Array
    #
    NumArray = arr.array( 'B', [] )
    #    
    #
    for i in range(0,Length,2):       # only every second 
        Byte = int( String[i:i+2], 16 )
        NumArray.append( Byte )
    #endfor
    #
    #
    return NumArray
    #
#enddef
#
#
#
#
#
def parse_hex_line( line, ByteDict ):
    #
    #
    if len( line ) == 0: 
        return
    #endif
    #    
    #
    if line[0] != ":":
        print( "" )
        print( "Stop Parser" )   
        print( "Line must start with :" )   
        print( "Line : {}".format( line ) )   
        print( "" )
        #
        Show_Result_and_Exit()
        #
    #endif
    #
    #
    #
    # convert String into NumArray
    #
    NumArray   = String_to_Array( line )
    #
    #    
    # Intel Hex Assignment (check if length is OK)     
    #
    DataCount  = NumArray[0]
    #
    RecordLen  = len( NumArray )
    #
    if DataCount != (RecordLen-5):               # 5 == 1x (Len) + 2x (Adr) + 1x (Typ) + 1x (CRC)
        print( "" )
        print( "Stop Parser" )   
        print( "Length of Record not OK" )
        print( "DataCount : {}".format( DataCount ) )   
        print( "RecordLen : {}".format( RecordLen ) )   
        print( "" )
        #
        Show_Result_and_Exit()
        #
    #endif
    #
    #    
    # further Intel Hex Assignment     
    #
    Address    = NumArray[1]*256+NumArray[2]
    RecordType = NumArray[3]
    DataArray  = NumArray[4:-1]                  # remaining without last
    CRCNum     = NumArray[-1]                    # last is CRC
    #
    #
    #
    # check if CRC is OK
    #
    CRC_OK = Calc_CRC( NumArray )
    #
    if 0x00 != CRC_OK:
        print( "" )
        print( "Stop Parser" )   
        print( "CRC check not Zero" )
        print( "CRC_OK : {}".format( CRC_OK ) )   
        print( "Line   : {}".format( line ) )   
        print( "" )
        #
        Show_Result_and_Exit()
        #
    #endif
    #
    #
    #
    #
    DataString = Array_to_String(DataArray)      # convert data back to string for printing
    #
    RecordInfo = "Adr:{:04X} DatCnt:{:03d} CRC={:02X} Typ:{} Dat:{}".format( Address, DataCount, CRCNum, IntelHexRecordTypes[RecordType], DataString )
    #    
    #
    # print( RecordInfo )
    #
    #
    #
    # add to Dictionary
    #
    if RecordType == 0:
        for Byte in DataArray:
            # print( "{:04X} : {:02X}".format( Address, Byte) )
            ByteDict[Address] = Byte
            Address += 1;
        #endfor
    #endif
    #
    #
#enddef
#
#
#
#    
#
# Assemble_Hex_String 
#
def Assemble_Hex_String( Length, Address, Type, DataArray ):
    #
    InteHexArray   = arr.array( 'B', [] )
    #
    InteHexArray.append( Length )
    #
    InteHexArray.append( Address>>8 )      # hi part
    #
    InteHexArray.append( Address&0xFF )    # lo part
    #
    InteHexArray.append( Type )
    #
    InteHexArray.extend( DataArray )
    #
    CRC = Calc_CRC( InteHexArray )
    #
    InteHexArray.append( CRC )
    #
    if 0 != Calc_CRC( InteHexArray ):     # only double check, if CRC was calculated correctly
        #
        print( "ERROR CRC" )
        #
        Show_Result_and_Exit()
        #
    #endif
    #
    String = ":" + Array_to_String( InteHexArray )
    #
    return String
    #
#enddef
#
#
#
#
def Load_HEX_File_and_put_into_ByteDict( filename ):
    #    
    #    
    #    
    # Load complete HEX file at once
    #
    try:
        f = open( filename, 'rt' )
    except OSError:
        Error_and_Exit( "Could not open file: {}".format( filename ) )
    #
    #
    Lines = f.readlines()
    #
    f.close()
    #
    #
    #
    # Analyze each HEX line and put all Data Byte into a Dictionary with Address as key
    #
    ByteDict = {}
    #
    count = 0
    #
    # strip() removes leading and trailing spaces
    #
    # strip() also removes new line 
    #
    for line in Lines:
        #
        count += 1
        #
        Removed_Space_and_Newline = line.strip()
        #
        # print( "Line{0:03}: {1}".format( count, Removed_Space_and_Newline ) )
        #
        parse_hex_line( Removed_Space_and_Newline, ByteDict )
        #
        #
    #endfor
    #
    #
    # sort dictionary, therefore the access is always in address order
    #
    sorted_dict = Sort_Dictionary_Regarding_Address( ByteDict )
    #
    #
    return sorted_dict
    #
    #
    #
#enddef
#
#
#
#
def Write_HEX_file_from_ByteDictionary( ByteDict, Filename ):
    #
    #
    # Write HEX file
    #
    Hex_File   = Glob_DebugDir + Filename 
    #
    f2 = open( Hex_File,   'wt' )
    #
    LastAddress = -1
    LineFeed    = 0
    #
    DataHolder = DataClass( 0x0000 );
    #
    for Address, Byte in ByteDict.items():
        #
        # print( "{:04X} : {:02X}".format( Address, Byte) )
        #
        if LastAddress == -1:                                        # First time, start data
            #
            LineFeed = 0;
            #
            DataHolder.Clear_Set_Address_AddData( Address, Byte )
            #
            LastAddress = Address
            #
            txt = ":020000040000fa"                                  # Print another Start address
            #
            # print( txt )
            #
            f2.write( txt + "\n" ) 
            #
        elif Address > (LastAddress+1):                              # Gap in Address, print and start data again
            #
            LineFeed = 0;
            #
            Type   = 0
            #
            (LineAddress, NumData, DataArray) = DataHolder.GetData()
            #
            txt = Assemble_Hex_String( NumData, LineAddress, Type, DataArray )
            #
            # print( txt )
            #
            f2.write( txt + "\n" ) 
            #
            DataHolder.Clear_Set_Address_AddData( Address, Byte )
            #
            LastAddress = Address
            #
            txt = ":020000040000fa"                                  # Print another Start address
            #
            # print( txt )
            #
            f2.write( txt + "\n" ) 
            #
        elif LineFeed == 1:                                          # Data was num > 32, print and start data again
            #
            LineFeed = 0;
            #
            Type   = 0
            #
            (LineAddress, NumData, DataArray) = DataHolder.GetData()
            #
            txt = Assemble_Hex_String( NumData, LineAddress, Type, DataArray )
            #
            # print( txt )
            #
            f2.write( txt + "\n" ) 
            #
            DataHolder.Clear_Set_Address_AddData( Address, Byte )
            #
            LastAddress = Address
            #
        else:                                                        # Add data
            #
            #
            NumData = DataHolder.AddData( Byte )
            #
            if NumData > 31:
               LineFeed = 1                                          # to indicate, starting with next Byte to have an New Line
            #endif
            #
            LastAddress = Address
            #
        #endif
        #
        #
    #endfor
    #
    # Write last portion
    #
    Type   = 0
    #
    (LineAddress, NumData, DataArray) = DataHolder.GetData()
    #
    txt = Assemble_Hex_String(NumData, LineAddress, Type, DataArray )
    #
    # print( txt )
    #
    f2.write( txt + "\n" ) 
    #
    txt = ":00000001FF"
    #
    # print( txt )
    #
    f2.write( txt + "\n" ) 
    #
    f2.close()
    #
    #
#enddef
#
#
#
#
#
#   ____       _      _____
#  |  _ \     / \    |_   _|
#  | | | |   / _ \     | |
#  | |_| |  / ___ \    | |
#  |____/  /_/   \_\   |_|
#
#
#
#
#
# Adding the LineAddress, the Data and Counting the data  
#
class DataClass:
   #
   # init during instantiation, automatically called
   #
   def __init__( self, Address ):
      self.Clear_and_Set_Address( Address )
   #enddef  
   #
   def Clear_and_Set_Address( self, Address ):
      self.Address   = Address
      self.DataArray = arr.array( 'B', [] )
      self.Count     = 0      
   #enddef
   #
   def AddData( self, Byte ):
      self.DataArray.append( Byte )
      self.Count  += 1      
      return self.Count
   #enddef
   #
   def Clear_Set_Address_AddData( self, Address, Byte ):
      self.Clear_and_Set_Address( Address )
      self.AddData( Byte )
   #enddef
   #
   def GetData( self ):
      return ( self.Address, self.Count, self.DataArray )
   #enddef
   #  
#endclass
#
#
#
#
def Load_DAT_File_into_Dictionary( filename ):
    #
    #
    #
    #
    # Read File
    #
    try:
        f = open( filename, 'rt' )
    except OSError:
        Error_and_Exit( "Could not open file: {}".format( filename ) )
    #
    #
    #
    # read alle lines at once
    #
    ReadLines = f.readlines()
    #
    f.close()
    #
    #
    #
    #
    #
    # Put into List
    #
    WantedLines = []
    #
    #
    # strip() removes leading and trailing spaces
    #
    # strip() also removes new line ?
    #
    # strip() also removes empty line ? 
    #
    for line in ReadLines:
        #
        Removed_Space_and_Newline = line.strip()
        #
        # print( "Line{0:03}: {1}".format( count, Removed_Space_and_Newline ) )
        #
        # only if existing first char @
        #
        if "@" == Removed_Space_and_Newline[0]:
            #
            # Remove this char @   [1:] --> omit first char
            #
            WantedLines.append( Removed_Space_and_Newline[1:] )
            #
        #endif
        #
    #endfor
    #
    #
    #
    #
    #
    DoubleWord_Dic = {}
    #
    # Split lines in the two columns
    #
    # Put into dictionary 
    #
    count = 0
    # 
    for line in WantedLines:
        #
        count += 1
        #
        Split_Line = line.split( " " )
        #
        Address = int( Split_Line[0], 16 )
        Data    = int( Split_Line[1], 16 )
        #
        #
        if Address in DoubleWord_Dic:
            print( "Double Address found 0x{:0X4}".format(Address) )
            #
            Show_Result_and_Exit()
            #
        #endif
        #
        DoubleWord_Dic[Address] = Data
        #
    #endfor
    #
    #
    return DoubleWord_Dic
    #
#enddef
#
#
#
#
#
#
#
def Load_BIN_File_into_Dictionary( filename ):
    #
    #
    #
    #
    # Read File
    #
    try:
        f = open( filename, 'rb' )
    except OSError:
        Error_and_Exit( "Could not open file: {}".format( filename ) )
    #
    #
    #
    # read all bytes at once
    #
    bindata = f.read()
    #
    f.close()
    #
    #
    #
    #
    Numbytes = len( bindata )
    #
    print( 'Num Bytes   = ', Numbytes )
    #
    #
    BytePerLine  = 4
    #
    Lines        = int( Numbytes / BytePerLine )
    Remain       = Numbytes - Lines*BytePerLine
    #
    print( 'BytePerLine = ', BytePerLine )
    print( 'Lines       = ', Lines )
    print( 'Remain      = ', Remain )
    #
    #
    #
    #
    DoubleWord_Dic = {}
    #
    # Put into dictionary 
    #
    for Address in range( Lines ):
        #
        B = Address*BytePerLine
        #
        Data    = bindata[B+0]+256*bindata[B+1]+256*256*bindata[B+2]+256*256*256*bindata[B+3]
        #
        if Address in DoubleWord_Dic:
            #
            print( "Double Address found 0x{:0X4}".format(Address) )
            #
            Show_Result_and_Exit()
            #
        #endif
        #
        DoubleWord_Dic[Address] = Data
        #
    #endfor
    #
    if Lines == 0:
       Address = 0
    elif Remain > 0 :
       Address += 1   
    #
    if 0==Remain:
        pass
    elif 1==Remain:
        B                       = Address*BytePerLine
        Data                    = bindata[B+0]
        DoubleWord_Dic[Address] = Data
    elif 2==Remain:
        B                       = Address*BytePerLine
        Data                    = bindata[B+0]+256*bindata[B+1]
        DoubleWord_Dic[Address] = Data
    elif 3==Remain:
        B                       = Address*BytePerLine
        Data                    = bindata[B+0]+256*bindata[B+1]+256*256*bindata[B+2]
        DoubleWord_Dic[Address] = Data
    else:
        Error_and_Exit( "Error Load Bin File" )
    #
    return DoubleWord_Dic
    #
#enddef
#
#
#
#
def Load_BIN_File_into_ByteDic( filename ):
    #
    #
    #
    #
    # Read File
    #
    try:
        f = open( filename, 'rb' )
    except OSError:
        Error_and_Exit( "Could not open file: {}".format( filename ) )
    #
    #
    #
    # read all bytes at once
    #
    bindata = f.read()
    #
    f.close()
    #
    #
    #
    #
    Numbytes = len( bindata )
    #
    print( 'Num Bytes   = ', Numbytes )
    #
    #
    #
    #
    ByteDic = {}
    #
    # Put into dictionary 
    #
    for Address in range( Numbytes ):      # start at 0
        #
        Data    = bindata[Address]
        #
        if Address in ByteDic:
            #
            Error_and_Exit( "Double Address found 0x{:0X4}".format(Address) )            
            #
        #endif
        #
        ByteDic[Address] = Data
        #
    #endfor
    #
    #
    return ByteDic
    #
#enddef
#
#
#
#
#
#
def Save_Dictionary_into_DebugDir_and_create_Buffer_with_Filler( ByteDict, Filename ):
    #
    #
    MinByteAddress = min( ByteDict )
    MaxByteAddress = max( ByteDict )
    #
    print( "MinByteAddress", MinByteAddress )
    print( "MaxByteAddress", MaxByteAddress )
    #
    MinWordAddress = int( MinByteAddress/2 )
    MaxWordAddress = int( MaxByteAddress/2 )
    #
    print( "MinWordAddress", MinWordAddress )
    print( "MaxWordAddress", MaxWordAddress )
    #
    if MinWordAddress != 0x0000:
        print( "Warning : MinWordAddress should be 0" )
        print( "MinWordAddress will be set to 0" )
        MinWordAddress = 0x0000;
        print( "MinWordAddress", MinWordAddress )
    #
    if MaxWordAddress != 0x3F7F:
        print( "Warning : MaxWordAddress should be 0x3F7F" )
        print( "MinWordAddress will be set to 0x3F7F" )
        MaxWordAddress = 0x3F7F;
        print( "MaxWordAddress", MaxWordAddress )    
    #
    # create empty array
    #  
    Buffer_U16  = arr.array( 'I', [] )
    #
    #
    REROM_File = Glob_DebugDir + Filename 
    #
    f5 = open( REROM_File, 'wt' )
    #
    #
    count = 0
    #
    ByteFiller = 0x00
    WordFiller = 0x0000
    #
    REROM_adr = -1
    REROM_str = ""
    #
    for WordAddr in range( MinWordAddress, MaxWordAddress+1 ):
        #
        value0 = ByteDict.get( WordAddr*2+0 )
        value1 = ByteDict.get( WordAddr*2+1 )
        #
        if None == value0 and None == value1:
            value = WordFiller
        elif None == value0:
            value = ByteFiller + 256 * value1
        elif None == value1:
            value = value0     + 256 * ByteFiller
        else:
            value = value0     + 256 * value1
        #
        Buffer_U16.append( value )
        #
        if -1 == REROM_adr:
            REROM_adr = WordAddr
        #
        REROM_str += "{:04X} ".format( value )
        #
        count += 1
        #
        if 0 == count % 8:
           f5.write( "{:08X} = ".format( REROM_adr ) )
           f5.write( "{}".format( REROM_str ) ) 
           f5.write( "\n" )
           REROM_str = ""
           REROM_adr = -1
        #endif
        #
    #endfor
    #
    if REROM_adr > -1:
       f5.write( "{:08X} = ".format( REROM_adr ) )
       f5.write( "{} ".format( REROM_str ) ) 
       f5.write( "\n" )
    #endif
    #
    f5.close()
    #
    #
    #
    return Buffer_U16
    #
    #
#enddef
#
#
def Save_Dictionary_into_DebugDir_and_create_Buffer( ByteDict, Filename ):
    #
    #
    MaxKey = max(ByteDict)
    MinKey = min(ByteDict)
    #
    print( "MinKey", MinKey)
    print( "MaxKey", MaxKey)
    #
    # create empty array
    #  
    Buffer_U16  = arr.array( 'I', [] )
    #
    #
    REROM_File = Glob_DebugDir + Filename 
    #
    f5 = open( REROM_File, 'wt' )
    #
    #
    #
    DoubleWord_Dic = Convert_ByteDict_into_DoubleWord_Dic_with_Filler( ByteDict )
    #
    #
    count = 0
    # 
    for key, value in DoubleWord_Dic.items():
        #
        #
        Address  = key
        Data     = value
        #
        DataLow  = Data &  0xFFFF
        DataHigh = Data >> 16
        #
        Buffer_U16.append( DataLow )
        count += 1
        #
        Buffer_U16.append( DataHigh )
        count += 1
        #
        if 0 == count % 8:
           f5.write( "{:08X} = ".format( count-8 ) )
           for i in range(-8,0):
              f5.write( "{:04X} ".format( Buffer_U16[count+i] ) ) 
           #endfor
           f5.write( "\n" ) 
        #endif
        #
        #
    #endfor
    #
    f5.close()
    #
    #
    #
    return Buffer_U16
    #
    #
#enddef
#
#
#
#
def Write_Byte_file_from_ByteDictionary( ByteDict, Filename ):
    #
    # Write Dat File
    #
    Dat_File   = Glob_DebugDir + Filename 
    #
    f1 = open( Dat_File,   'wt' )
    #
    Last_Value = -1
    # 
    for key, value in ByteDict.items():
        # 
        # 
        if key < Last_Value:
            print( "Error Dictionary Order ByteDict: " + Filename )
            #
            Show_Result_and_Exit()
            #
        #endif
        #
        Last_Value = key
        #
        #
        Address  = key
        Data     = value
        #
        f1.write( "@{:04x} {:02x}\n".format( Address, Data ) ) 
        #
    #endfor
    #
    f1.close()
    #
    #
#enddef
#
#
#
#
def Write_DAT_file_from_DoubleWord_Dic( DoubleWord_Dic, Filename ):
    #
    # Write Dat File
    #
    Dat_File   = Glob_DebugDir + Filename 
    #
    f1 = open( Dat_File,   'wt' )
    #
    Last_Value = -1
    # 
    for key, value in DoubleWord_Dic.items():
        # 
        # 
        if key < Last_Value:
            print( "Error Dictionary Order DoubleWord_Dic: " + Filename )
            #
            Show_Result_and_Exit()
            #
        #endif
        #
        Last_Value = key
        #
        #
        Address  = key
        Data     = value
        #
        f1.write( "@{:04x} {:08x}\n".format( Address, Data ) ) 
        #
    #endfor
    #
    f1.close()
    #
    #
#enddef
#
#
#
#
#
def Write_Linear_Word_file_from_Buffer( Buffer, Filename ):
    #
    # Write Dat File
    #
    Dat_File   = Glob_DebugDir + Filename 
    #
    f1 = open( Dat_File,   'wt' )
    #
    count = 0
    # 
    for value in Buffer:
        #
        #
        f1.write( "{:04x}\n".format( value ) ) 
        #
    #endfor
    #
    f1.close()
    #
    #
#enddef
#
#
#
#
def Write_Headerfile_from_ByteDict( ByteDict, Filename ):
    #
    MinByteAddress = min( ByteDict )
    MaxByteAddress = max( ByteDict )
    #
    print( "MinByteAddress", MinByteAddress )
    print( "MaxByteAddress", MaxByteAddress )
    #
    MinWordAddress = int( MinByteAddress/2 )
    MaxWordAddress = int( MaxByteAddress/2 )
    #
    print( "MinWordAddress", MinWordAddress )
    print( "MaxWordAddress", MaxWordAddress )
    #
    if MinWordAddress != 0x0000:
        print( "Warning : MinWordAddress should be 0" )
        print( "MinWordAddress will be set to 0" )
        MinWordAddress = 0x0000;
        print( "MinWordAddress", MinWordAddress )
    #
    if MaxWordAddress != 0x3F7F:
        print( "Warning : MaxWordAddress should be 0x3F7F" )
        print( "MinWordAddress will be set to 0x3F7F" )
        MaxWordAddress = 0x3F7F;
        print( "MaxWordAddress", MaxWordAddress )
    #
    # Write Header File
    #
    Header_File0   = "RadioModem_UBX100.h" 
    Header_File1   = Glob_DebugDir + Filename 
    #
    f0 = open( Header_File0,   'wt' )
    f1 = open( Header_File1,   'wt' )
    #
    #
    Copyright=(
       '/*\n'
       ' * Copyright 2025 NXP\n'
       ' *\n'
       ' * NXP Proprietary. This software is owned or controlled by NXP and may only be\n'
       ' * used strictly in accordance with the applicable license terms.  By expressly\n'
       ' * accepting such terms or by downloading, installing, activating and/or\n'
       ' * otherwise using the software, you are agreeing that you have read, and that\n'
       ' * you agree to comply with and are bound by, such license terms.  If you do not\n'
       ' * agree to be bound by the applicable license terms, then you may not retain,\n'
       ' * install, activate or otherwise use the software.\n'
       ' */\n'
       '\n'
    )
    #
    f0.write( Copyright ) 
    f1.write( Copyright ) 
    #
    f0.write( "uint8_t const RadioModem_UBX100_bin[] = {\n" ) 
    f1.write( "uint8_t const RadioModem_UBX100_bin[] = {\n" ) 
    #
    #
    count = 0
    # 
    #
    ByteFiller   = 0x00
    WordFiller   = 0x0000
    #
    BytesPerLine = 19
    #
    #
    DataStr      = "    "     # beginning spaces
    #
    #
    for WordAddr in range( MinWordAddress, MaxWordAddress+1 ):
        #
        value0 = ByteDict.get( WordAddr*2+0 )
        value1 = ByteDict.get( WordAddr*2+1 )
        #
        if None == value0 and None == value1:
            value = WordFiller
        elif None == value0:
            value = ByteFiller + 256 * value1
        elif None == value1:
            value = value0     + 256 * ByteFiller
        else:
            value = value0     + 256 * value1
        #
        valueA = value & 0xFF
        valueB = int(value/256)
        #
        #
        DataStr += "0x{:02X}, ".format( valueA )
        #
        count += 1
        #
        if 0 == count % BytesPerLine:
           f0.write( "{}\n".format( DataStr[:-1] ) )     # -1, remove last space
           f1.write( "{}\n".format( DataStr[:-1] ) )     # -1, remove last space
           DataStr = "    "
        #endif
        #
        #
        DataStr += "0x{:02X}, ".format( valueB )       
        #
        count += 1
        #
        if 0 == count % BytesPerLine:
           f0.write( "{}\n".format( DataStr[:-1] ) )     # -1, remove last space
           f1.write( "{}\n".format( DataStr[:-1] ) )     # -1, remove last space
           DataStr = "    "
        #endif
        #
    #endfor
    #
    if not "" == DataStr:
       f0.write( "{}".format( DataStr[:-2] ) )        # -2, remove last space and comma
       f1.write( "{}".format( DataStr[:-2] ) )        # -2, remove last space and comma
    #endif
    #    
    f0.write( "};\n" ) 
    f1.write( "};\n" ) 
    #    
    f0.write( "uint32_t RadioModem_UBX100_bin_len = {};".format( count ) ) 
    f1.write( "uint32_t RadioModem_UBX100_bin_len = {};".format( count ) ) 
    #
    f0.close()
    f1.close()
    #
    #
#enddef
#
#
#
def Write_Linear_DisAss_file_from_Buffer( Buffer, Filename1, Filename2 ):
    #
    #
    #
    # Write Dat File
    #
    #
    #
    Dat_File1  = Glob_DebugDir + Filename1
    #
    f1 = open( Dat_File1,   'wt' )
    #
    count = 0
    # 
    for value in Buffer:
        #
        f1.write( "{:04x} : {:04x} {:016b} {}\n".format( count, value, value, CommandsDict.get( value, "-" ) ) ) 
        #
        count += 1
        #
    #endfor
    #
    f1.close()
    #
    #
    if Glob_DoDisAss:
        #
        #
        Dat_File2   = Glob_DebugDir + Filename2
        #
        f2 = open( Dat_File2,  'wt' )
        #
        count    = 0
        skipNext = 0
        # 
        for value in Buffer:
            #        
            #        
            # go through DisassemblerList, if command is found then break       
            #
            Command = "ERROR"
            #        
            for Part in DisassemblerList:
                #
                Word1_BitH = Part[0]
                Word1_MskH = Part[1]
                Word2_BitH = Part[2]
                Word2_MskH = Part[3]
                Number     = Part[4]
                Command    = Part[5]
                #
                if Word1_BitH == (value&Word1_MskH):
                   break
                #endif
            #endfor
            #
            #
            # print command
            #
            if 0 == skipNext:
                f2.write( "{:04x} : {:04x} {:016b} {} {}\n".format( count, value, value, Number, Command ) ) 
            elif 1 == skipNext:
                f2.write( "{:04x} : {:04x} {:016b} {} {}\n".format( count, value, value, Number, "|" ) )
                Number = 1                             # after 2 word command, don't skip next command             
            else:
                Error_and_Exit( "Error DisAss, Error SkipNext1" )
            #endif    
            #
            if 1 == Number:
                skipNext = 0
            elif 2 == Number:
                skipNext = 1
            else:
                Error_and_Exit( "Error DisAss, Error SkipNext2" )
            #endif
            #
            #
            count += 1
            #
        #endfor
        #
        f2.close()
        #
    #endif
    #
#enddef
#
#
#
#
#
#
def Convert_ByteDict_into_DoubleWord_Dic( ByteDict ):
    #
    #
    DoubleWord_Dic = {}
    #
    for key, value in ByteDict.items():
        #
        Address = key>>2
        mod     = ( key % 4 )
        #
        if Address in DoubleWord_Dic:
           DoubleWord_Dic[Address] += (value<<(mod*8))
        else:
           DoubleWord_Dic[Address] = (value<<(mod*8))
        #endif
        #
    #endif
    #
    DoubleWord_Dic = Sort_Dictionary_Regarding_Address( DoubleWord_Dic )
    #
    return DoubleWord_Dic
    #
#endif
#
#
#
def Convert_ByteDict_into_DoubleWord_Dic_with_Filler( ByteDict ):
    #
    #
    MinByteAddress = min( ByteDict )
    MaxByteAddress = max( ByteDict )
    #
    print( "MinByteAddress", MinByteAddress )
    print( "MaxByteAddress", MaxByteAddress )
    #
    MinDWordAddress = int( MinByteAddress/4 )
    MaxDWordAddress = int( MaxByteAddress/4 )
    #
    print( "MinDWordAddress", MinDWordAddress )
    print( "MaxDWordAddress", MaxDWordAddress )
    #
    if MinDWordAddress != 0x0000:
        print( "Warning : MinDWordAddress should be 0" )
        print( "MinDWordAddress will be set to 0" )
        MinDWordAddress = 0x0000;
        print( "MinDWordAddress", MinDWordAddress )
    #
    if MaxDWordAddress != 0x1FBF:
        print( "Warning : MaxDWordAddress should be 0x1FBF" )
        print( "MaxDWordAddress will be set to 0x1FBF" )
        MaxDWordAddress = 0x1FBF;
        print( "MaxDWordAddress", MaxDWordAddress )
    
    #
    # create empty dict
    #  
    DoubleWord_Dic = {}
    #
    #
    ByteFiller = 0x00
    WordFiller = 0x0000
    #
    #
    for DWordAddr in range( MinDWordAddress, MaxDWordAddress+1 ):
        #
        value0 = ByteDict.get( DWordAddr*4+0 )
        value1 = ByteDict.get( DWordAddr*4+1 )
        value2 = ByteDict.get( DWordAddr*4+2 )
        value3 = ByteDict.get( DWordAddr*4+3 )
        #
        if None == value0 and None == value1:
            valueA = WordFiller
        elif None == value0:
            valueA = ByteFiller + 256 * value1
        elif None == value1:
            valueA = value0     + 256 * ByteFiller
        else:
            valueA = value0     + 256 * value1
        #
        if None == value2 and None == value3:
            valueB = WordFiller
        elif None == value2:
            valueB = ByteFiller + 256 * value3
        elif None == value3:
            valueB = value2     + 256 * ByteFiller
        else:
            valueB = value2     + 256 * value3
        #
        value = valueA + 256*256*valueB
        #
        DoubleWord_Dic[DWordAddr] = value
        #    
    #endif
    #
    DoubleWord_Dic = Sort_Dictionary_Regarding_Address( DoubleWord_Dic )
    #
    return DoubleWord_Dic
    #
#endif
#
#
#
#
#
#
#
def Convert_DoubleWord_Dic_into_ByteDict( DoubleWord_Dic ):
    #
    #
    ByteDict = {}
    #
    for key, value in DoubleWord_Dic.items():
        #
        Address = key * 4
        #
        A0 = Address + 0
        A1 = Address + 1
        A2 = Address + 2
        A3 = Address + 3
        #
        D0 = (value >> (0*8) ) & 0x000000FF
        D1 = (value >> (1*8) ) & 0x000000FF
        D2 = (value >> (2*8) ) & 0x000000FF
        D3 = (value >> (3*8) ) & 0x000000FF
        #
        ByteDict[A0] = D0
        ByteDict[A1] = D1
        ByteDict[A2] = D2
        ByteDict[A3] = D3
        #
    #endif
    #
    ByteDict = Sort_Dictionary_Regarding_Address( ByteDict )
    #
    return ByteDict
    #
#endif
#
#
#
#
def Sort_Dictionary_Regarding_Address( Unsorted_Dict ):
    #
    # sort regarding address
    #
    Sorted_Keys_List = sorted( Unsorted_Dict.keys() )
    #
    #
    New_Sorted_Dic = {}
    #
    for key in Sorted_Keys_List:
        New_Sorted_Dic[key] = Unsorted_Dict[key]
    #endfor
    #
    #
    return New_Sorted_Dic
    #
#endif
#
#    
#
#
#
#
#
#
#     _ __ ___     __ _  (_)  _ __  
#    | '_ ` _ \   / _` | | | | '_ \ 
#    | | | | | | | (_| | | | | | | |
#    |_| |_| |_|  \__,_| |_| |_| |_|
# 
#
#
# the tkinter window
#
masterWindow               = Tk()
#
#
# don't show this window, as we only want to use messagebox and file dialog
#
masterWindow.withdraw()
#
#
# evaluate the script environment variables
#
thisScriptfilename         = sys.argv[0]
partPathname               = os.path.dirname( sys.argv[0] )        
fullPathname               = os.path.abspath(partPathname)
PythonExtension            = os.path.splitext( thisScriptfilename )[1]
#
#
#
#
#
#
# print Environment Variables
#
print("") 
print( "ThisScriptfilename         = {}".format( thisScriptfilename       ) )             
print( "Path Part                  = {}".format( partPathname             ) )
print( "Full Path                  = {}".format( fullPathname             ) ) 
print( "Python Extension           = {}".format( PythonExtension          ) ) 
print( "Python Info                = {}".format( sys.version              ) ) 
print( "Python Version             = {}".format( sys.version_info         ) ) 
print( "Python getwindowsversion   = {}".format( sys.getwindowsversion()  ) ) 
print("") 
#
#
#
#
#
#
#
#
#
#      ___
#     |__ \
#       / /
#      |_|
#      (_)
#
Selected_FULL_Filename = filedialog.askopenfilename(
    initialdir = fullPathname,
    title      = "Select File",
    filetypes  = (("Data Files","*.hex;*.dat;*.bin"),("HEX Files","*.hex"),("DAT Files","*.dat"),("Bin Files","*.bin"),("All files","*.*"))
    ) 
#
#
#
# if cancel was pressed, exit python
#
if not Selected_FULL_Filename:
    #
    print( 'End by User Cancel' ) 
    #
    Show_Result_and_Exit()
    #
#endif
#
#
#
#
# create output filenames
#
print( "Selected_FULL_Filename     = {}".format( Selected_FULL_Filename ) )             
#
#
# Split the pathname by the last slash into a pair, (head, tail), (if last char is backslash, the tail is empty)
#
(Drive_and_Path, FileName_and_Ext) = os.path.split( Selected_FULL_Filename )
#
#
print( "Drive_and_Path             = {}".format( Drive_and_Path ) )             
print( "FileName_and_Ext           = {}".format( FileName_and_Ext ) )             
#
# Split the head by the ":"  into pair (drive,path) (check if UNC then the Drive starts with \\)
#
(Drive, Path)                      = os.path.splitdrive( Drive_and_Path )
#
print( "Drive                      = {}".format( Drive ) )             
#
print( "Path                       = {}".format( Path ) )             
#
#
#
#
#
#
# Split the tail by the "."  into pair (root,ext) 
#
(FileName, Ext)                    = os.path.splitext( FileName_and_Ext )
#
print( "FileName                   = {}".format( FileName ) )            
#
print( "Ext                        = {}".format( Ext ) )            
#
#
#
#
#
#
#
# Print current working directory
#
CurrentDir = os.getcwd()
#
print( "" )             
print( "Current working Dir        = {}".format( CurrentDir ) )             
#
#
#
# Now change the directory
#
os.chdir( Drive_and_Path )
#
#
#
# Print current working directory
#
CurrentDir = os.getcwd()
#
print( "New working Dir            = {}".format( CurrentDir ) )             
#
#
#
#
#
# Create Debug Directory
#
Python_Ver = "PY{:d}{:d}_".format( sys.version_info[0], sys.version_info[1] )
#
Glob_DebugDir = ".\\Debug_Log_Files_" + Python_Ver + FileName_and_Ext + "\\"
#
distutils.dir_util.mkpath( Glob_DebugDir )
#
#
#
#
# check FileName extention
#
if Ext.lower() == ".dat":
    #
    print( "" )
    print( "DAT file found" )             
    print( "" )
    #
    #
    #
    DoubleWord_Dic = Load_DAT_File_into_Dictionary( FileName_and_Ext )
    #
    #
    Write_DAT_file_from_DoubleWord_Dic( DoubleWord_Dic, "D0_Input_DWord.dat" )
    #
    #
    ByteDict = Convert_DoubleWord_Dic_into_ByteDict( DoubleWord_Dic )
    #
    #
    Write_Byte_file_from_ByteDictionary( ByteDict, "D1_Intermediate_Byte.dat" )
    #
    #
    Buffer_U16 = Save_Dictionary_into_DebugDir_and_create_Buffer_with_Filler( ByteDict, "D9_REROM_File.txt" )
    #
    Write_Linear_Word_file_from_Buffer( Buffer_U16, "D6_Linear_Buffer_Word.txt" )
    #
    Write_Linear_DisAss_file_from_Buffer( Buffer_U16, "D7_DisAss_Jumps.txt", "D8_DisAss_Details.txt" )
    #
    #
    #
    #
    Write_HEX_file_from_ByteDictionary( ByteDict, "D5_Hex_File_from_DAT.hex" )
    #
    #
    #
    Calculate_Signature_from_Buffer( Buffer_U16, "DA_Signatures.txt" )
    #
    Calculate_Sig32_from_Buffer( Buffer_U16, "DB_CRC32.txt" )
    #
    #
    Write_Headerfile_from_ByteDict( ByteDict, "DC_Headerfile.h" )
    #
    #   
    #   
elif Ext.lower() == ".hex":
    #   
    #   
    #   
    print( "" )
    print( "HEX file found" )             
    print( "" )
    #
    #
    #
    ByteDict = Load_HEX_File_and_put_into_ByteDict( FileName_and_Ext )
    #
    Write_HEX_file_from_ByteDictionary( ByteDict, "D0_Input_Hex_File.hex" )
    #
    Write_Byte_file_from_ByteDictionary( ByteDict, "D1_Intermediate_Byte.dat" )
    #
    #
    Write_Headerfile_from_ByteDict( ByteDict, "DC_Headerfile.h" )
    #
    #
    DoubleWord_Dic = Convert_ByteDict_into_DoubleWord_Dic_with_Filler( ByteDict )
    #
    Write_DAT_file_from_DoubleWord_Dic( DoubleWord_Dic, "D2_DWord.dat" )
    #
    #
    ByteDict = Sort_Dictionary_Regarding_Address( ByteDict )
    #
    Write_Byte_file_from_ByteDictionary( ByteDict, "D3_Intermediate_Byte_after_Fill.dat" )
    #
    #
    #
    DoubleWord_Dic = Convert_ByteDict_into_DoubleWord_Dic_with_Filler( ByteDict )    
    #
    Write_DAT_file_from_DoubleWord_Dic( DoubleWord_Dic, "D4_DWord_after_Fill.dat" )
    #
    #
    #
    Write_HEX_file_from_ByteDictionary( ByteDict, "D5_Hex_File_after_Fill.hex" )
    #
    #
    #
    Buffer_U16 = Save_Dictionary_into_DebugDir_and_create_Buffer_with_Filler( ByteDict, "D9_REROM_File.txt" )
    #
    Write_Linear_Word_file_from_Buffer( Buffer_U16, "D6_Linear_Buffer_Word.txt" )
    #
    Write_Linear_DisAss_file_from_Buffer( Buffer_U16, "D7_DisAss_Jumps.txt", "D8_DisAss_Details.txt" )
    #
    #
    #
    Calculate_Signature_from_Buffer( Buffer_U16, "DA_Signatures.txt" )
    #
    Calculate_Sig32_from_Buffer( Buffer_U16, "DB_CRC32.txt" )
    #
    #
    #       
elif Ext.lower() == ".bin":
    #
    print( "" )
    print( "Bin file found" )             
    print( "" )
    #
    #
    #
    # DoubleWord_Dic = Load_BIN_File_into_Dictionary( FileName_and_Ext )
    #
    ByteDict         = Load_BIN_File_into_ByteDic( FileName_and_Ext )
    #
    DoubleWord_Dic   = Convert_ByteDict_into_DoubleWord_Dic_with_Filler( ByteDict )    
    #
    Write_DAT_file_from_DoubleWord_Dic( DoubleWord_Dic, "D0_Input_DWord.dat" )
    #
    Write_Byte_file_from_ByteDictionary( ByteDict, "D1_Intermediate_Byte.dat" )
    #
    #
    #
    Buffer_U16       = Save_Dictionary_into_DebugDir_and_create_Buffer_with_Filler( ByteDict, "D9_REROM_File.txt" )
    #
    Write_Linear_Word_file_from_Buffer( Buffer_U16, "D6_Linear_Buffer_Word.txt" )
    #
    Write_Linear_DisAss_file_from_Buffer( Buffer_U16, "D7_DisAss_Jumps.txt", "D8_DisAss_Details.txt" )
    #
    Write_Headerfile_from_ByteDict( ByteDict, "DC_Headerfile.h" )
    #
    Write_HEX_file_from_ByteDictionary( ByteDict, "D5_Hex_File_from_DAT.hex" )
    #
    Calculate_Signature_from_Buffer( Buffer_U16, "DA_Signatures.txt" )
    #
    Calculate_Sig32_from_Buffer( Buffer_U16, "DB_CRC32.txt" )
    #
    #
    #
else:
    #       
    print( "" )
    print( "Wrong file found" )             
    print( "Stop excecution" )             
    print( "" )
    #
    Show_Result_and_Exit()
    #
#endif
#
#
# Test dictionary
#
# print( CommandsDict[0x6840] )
#
# print( CommandsDict.get( 0x6840, "Not Found" ) )
#
# print( CommandsDict.get( 0x0000, "Not Found" ) )
#
#
Show_Result_and_Exit()
#
#
#
#           
#           
#     _____   _   _   ____
#    | ____| | \ | | |  _ \
#    |  _|   |  \| | | | | |
#    | |___  | |\  | | |_| |
#    |_____| |_| \_| |____/     m a i n 
#
#
#
    #
