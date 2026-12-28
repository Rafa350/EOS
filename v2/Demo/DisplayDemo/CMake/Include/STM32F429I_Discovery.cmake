block(SCOPE_FOR VARIABLES)

    # Declara les carpetes
    #
    set(bsp_dir "${LIB_DIR}/BSP/STM32F429I-Discovery")
    set(hal_dir "${LIB_DIR}/HAL")
    set(cmsis_core_dir "${LIB_DIR}/CMSIS_CORE")
    set(cmsis_device_dir "${LIB_DIR}/CMSIS_DEVICE")

    # Declara la llista de moduls a afeigit
    #
    set(modules
        sdram
    )

    # Prepara la llista de fonts dels moduls seleccionats
    #
    set(sources "${bsp_dir}/stm32f429i_discovery.c")
    foreach(module IN LISTS modules)
        list(APPEND sources "${bsp_dir}/stm32f429i_discovery_${module}.c")
    endforeach()

    # Defineix la llibraria
    #
    add_library(bsp_component OBJECT ${sources})
    target_include_directories(bsp_component PUBLIC
        "${bsp_dir}"
        "${hal_dir}/Inc"
        "${hal_dir}/Inc/Legacy"
        "${cmsis_core_dir}/Include"
        "${cmsis_device_dir}/Include"
        "${CMAKE_SOURCE_DIR}/Application/Include/STM32F4"
    )
    target_compile_definitions(bsp_component PUBLIC
        USE_HAL_DRIVER
        STM32F429xx
    )
    target_link_libraries(bsp_component PUBLIC cpu_component)

endblock()
