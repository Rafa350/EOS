block(SCOPE_FOR VARIABLES)

    # Declara les carpetes
    #
    set(hal_dir "${LIB_DIR}/HAL")
    set(cmsis_core_dir "${LIB_DIR}/CMSIS_CORE")
    set(cmsis_device_dir "${LIB_DIR}/CMSIS_DEVICE")

    # Declara la llista de moduls a afeigit
    #
    set(hal_modules
        cortex
        dma
        gpio
        pwr
        pwr_ex
        rcc
        rcc_ex
        sdram
        tim
        tim_ex
    )
    set(ll_modules
        fmc)

    # Prepara la llista de fonts dels moduls seleccionats
    #
    if (EOS_PLATFORM_NAME MATCHES "^STM32F4")
        set(hal_module_prefix "stm32f4xx_hal")
        set(ll_module_prefix "stm32f4xx_ll")
    elseif(EOS_PLATFORM_NAME MATCHES "^STM32G0")
        set(hal_module_prefix "stm32g0xx_hal")
        set(ll_module_prefix "stm32g0xx_ll")
    else()
        message(FATAL_ERROR "Invalid value in EOS_PLATFORM_NAME.")
    endif()
    set(sources "${hal_dir}/Src/${hal_module_prefix}.c")
    foreach(hal_module IN LISTS hal_modules)
        list(APPEND sources "${hal_dir}/Src/${hal_module_prefix}_${hal_module}.c")
    endforeach()
    foreach(ll_module IN LISTS ll_modules)
        list(APPEND sources "${hal_dir}/Src/${ll_module_prefix}_${ll_module}.c")
    endforeach()

    # Defineix la llibraria
    #
    add_library(stm32hal_component OBJECT ${sources})
    target_include_directories(stm32hal_component PUBLIC
        "${hal_dir}/Inc"
        "${hal_dir}/Inc/Legacy"
        "${cmsis_core_dir}/Include"
        "${cmsis_device_dir}/Include"
        "${CMAKE_SOURCE_DIR}/Application/Include/STM32F4"
    )
    if(EOS_PLATFORM_NAME MATCHES "^STM32F429")
        set(hal_platform_id "STM32F429xx")
    else()
        message(FATAL_ERROR "Invalid value in EOS_PLATFORM_NAME.")
    endif()
    target_compile_definitions(stm32hal_component PUBLIC
        USE_HAL_DRIVER
        ${hal_platform_id}
    )
    target_link_libraries(stm32hal_component PUBLIC cpu_component)

    message(STATUS "[ STM32 HAL ]================================================")
    message(STATUS "  Platform name                : " ${EOS_PLATFORM_NAME})
    message(STATUS "  STM32 HAL platform identitier: " ${hal_platform_id})
    message(STATUS "=============================================================")
    message(STATUS)

endblock()
