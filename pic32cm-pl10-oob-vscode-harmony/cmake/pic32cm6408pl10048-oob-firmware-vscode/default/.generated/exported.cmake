set(DEPENDENT_MP_BIN2HEXpic32cm6408pl10048_oob_firmware_vscode_default_M_MV22CM "c:/Program Files/Microchip/xc32/v5.00/bin/xc32-bin2hex.exe")
set(DEPENDENT_DEPENDENT_TARGET_ELFpic32cm6408pl10048_oob_firmware_vscode_default_M_MV22CM ${CMAKE_CURRENT_LIST_DIR}/../../../../out/pic32cm6408pl10048-oob-firmware-vscode/default.elf)
set(DEPENDENT_TARGET_DIRpic32cm6408pl10048_oob_firmware_vscode_default_M_MV22CM ${CMAKE_CURRENT_LIST_DIR}/../../../../out/pic32cm6408pl10048-oob-firmware-vscode)
set(DEPENDENT_BYPRODUCTSpic32cm6408pl10048_oob_firmware_vscode_default_M_MV22CM ${DEPENDENT_TARGET_DIRpic32cm6408pl10048_oob_firmware_vscode_default_M_MV22CM}/${sourceFileNamepic32cm6408pl10048_oob_firmware_vscode_default_M_MV22CM}.c)
add_custom_command(
    OUTPUT ${DEPENDENT_TARGET_DIRpic32cm6408pl10048_oob_firmware_vscode_default_M_MV22CM}/${sourceFileNamepic32cm6408pl10048_oob_firmware_vscode_default_M_MV22CM}.c
    COMMAND ${DEPENDENT_MP_BIN2HEXpic32cm6408pl10048_oob_firmware_vscode_default_M_MV22CM} --image ${DEPENDENT_DEPENDENT_TARGET_ELFpic32cm6408pl10048_oob_firmware_vscode_default_M_MV22CM} --image-generated-c ${sourceFileNamepic32cm6408pl10048_oob_firmware_vscode_default_M_MV22CM}.c --image-generated-h ${sourceFileNamepic32cm6408pl10048_oob_firmware_vscode_default_M_MV22CM}.h --image-copy-mode ${modepic32cm6408pl10048_oob_firmware_vscode_default_M_MV22CM} --image-offset ${addresspic32cm6408pl10048_oob_firmware_vscode_default_M_MV22CM} 
    WORKING_DIRECTORY ${DEPENDENT_TARGET_DIRpic32cm6408pl10048_oob_firmware_vscode_default_M_MV22CM}
    DEPENDS ${DEPENDENT_DEPENDENT_TARGET_ELFpic32cm6408pl10048_oob_firmware_vscode_default_M_MV22CM})
add_custom_target(
    dependent_produced_source_artifactpic32cm6408pl10048_oob_firmware_vscode_default_M_MV22CM 
    DEPENDS ${DEPENDENT_TARGET_DIRpic32cm6408pl10048_oob_firmware_vscode_default_M_MV22CM}/${sourceFileNamepic32cm6408pl10048_oob_firmware_vscode_default_M_MV22CM}.c
    )
