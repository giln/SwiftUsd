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

#include "swiftUsd/Wrappers/UsdUtilsUsdzWrapper.h"

bool Overlay::UsdUtilsUsdzWrapper::CreateUsdzPackage(const std::string& assetPath,
                                                     const std::string& usdzFilePath,
                                                     const std::string& firstLayerName,
                                                     bool editLayersInPlace) {
    pxr::SdfAssetPath path(assetPath);
    return pxr::UsdUtilsCreateNewUsdzPackage(path,
                                             usdzFilePath,
                                             firstLayerName,
                                             editLayersInPlace);
}

bool Overlay::UsdUtilsUsdzWrapper::CreateARKitUsdzPackage(const std::string& assetPath,
                                                          const std::string& usdzFilePath,
                                                          const std::string& firstLayerName,
                                                          bool editLayersInPlace) {
    pxr::SdfAssetPath path(assetPath);
    return pxr::UsdUtilsCreateNewARKitUsdzPackage(path,
                                                  usdzFilePath,
                                                  firstLayerName,
                                                  editLayersInPlace);
}

bool SwiftUsdCreateUsdzPackage(const char* assetPath,
                               const char* usdzFilePath,
                               const char* firstLayerName,
                               bool editLayersInPlace) {
    const std::string asset = assetPath ? std::string(assetPath) : std::string();
    const std::string output = usdzFilePath ? std::string(usdzFilePath) : std::string();
    const std::string first = firstLayerName ? std::string(firstLayerName) : std::string();
    return Overlay::UsdUtilsUsdzWrapper::CreateUsdzPackage(asset,
                                                           output,
                                                           first,
                                                           editLayersInPlace);
}

bool SwiftUsdCreateARKitUsdzPackage(const char* assetPath,
                                    const char* usdzFilePath,
                                    const char* firstLayerName,
                                    bool editLayersInPlace) {
    const std::string asset = assetPath ? std::string(assetPath) : std::string();
    const std::string output = usdzFilePath ? std::string(usdzFilePath) : std::string();
    const std::string first = firstLayerName ? std::string(firstLayerName) : std::string();
    return Overlay::UsdUtilsUsdzWrapper::CreateARKitUsdzPackage(asset,
                                                                output,
                                                                first,
                                                                editLayersInPlace);
}
