module;

#include "Toolchain.h"

#ifndef EOS_TOOLCHAIN_ID
    #error "Undefined EOS_TOOLCHAIN_ID"
#endif


export module Eos.Toolchain;

import Eos.Types;


namespace eos {

    export enum  class ToolchainID {
        unknown,
        gcc,
        clang,
        xc32
    };

    namespace internal {

        template <ToolchainID id_>
        struct ToolchainX {
        };

        template <>
        struct ToolchainX<ToolchainID::gcc> {
            static constexpr ToolchainID id = ToolchainID::gcc;
        };

        template <>
        struct ToolchainX<ToolchainID::clang> {
            static constexpr ToolchainID id = ToolchainID::clang;
        };

        template <>
        struct ToolchainX<ToolchainID::xc32> {
            static constexpr ToolchainID id = ToolchainID::xc32;
        };

    }

    export using Toolchain = internal::ToolchainX<ToolchainID::EOS_TOOLCHAIN_ID>;
}
