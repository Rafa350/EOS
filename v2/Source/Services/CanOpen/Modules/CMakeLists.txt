target_sources(${TARGET_NAME}
    PUBLIC FILE_SET CXX_MODULES FILES
        CanOpen_PDOProducer.cpp
        CanOpen_PDOConsumer.cpp
        CanOpen_SDOClient.cpp
        CanOpen_SDOCommon.cpp
        CanOpen_SDOServer.cpp
        CanOpen_NMTCommon.cpp
        CanOpen_NMTMaster.cpp
        CanOpen_NMTSlave.cpp
        CanOpen_HBProducer.cpp
        CanOpen_HBConsumer.cpp
        CanOpen_HBCommon.cpp
        CanOpen_Module.cpp
)
