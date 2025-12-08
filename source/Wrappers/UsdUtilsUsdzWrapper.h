//===----------------------------------------------------------------------===//
// This source file is part of github.com/apple/SwiftUsd
//
// Copyright © 2025 Apple Inc. and the SwiftUsd project authors.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//  https://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.
//
// SPDX-License-Identifier: Apache-2.0
//===----------------------------------------------------------------------===//

#ifndef SWIFTUSD_WRAPPERS_USDUTILSUSDZWRAPPER_H
#define SWIFTUSD_WRAPPERS_USDUTILSUSDZWRAPPER_H

#include "swiftUsd/defines.h"
#include "pxr/usd/usdUtils/usdzPackage.h"
#include <string>

namespace Overlay {
    struct UsdUtilsUsdzWrapper {
        static bool CreateUsdzPackage(const std::string& assetPath,
                                      const std::string& usdzFilePath,
                                      const std::string& firstLayerName,
                                      bool editLayersInPlace);

        static bool CreateARKitUsdzPackage(const std::string& assetPath,
                                           const std::string& usdzFilePath,
                                           const std::string& firstLayerName,
                                           bool editLayersInPlace);
    };
}

extern "C" {
    bool SwiftUsdCreateUsdzPackage(const char* assetPath,
                                   const char* usdzFilePath,
                                   const char* firstLayerName,
                                   bool editLayersInPlace);

    bool SwiftUsdCreateARKitUsdzPackage(const char* assetPath,
                                        const char* usdzFilePath,
                                        const char* firstLayerName,
                                        bool editLayersInPlace);
}

#endif /* SWIFTUSD_WRAPPERS_USDUTILSUSDZWRAPPER_H */
