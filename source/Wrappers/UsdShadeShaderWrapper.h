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

#ifndef SWIFTUSD_WRAPPERS_USDSHADESHADERWRAPPER_H
#define SWIFTUSD_WRAPPERS_USDSHADESHADERWRAPPER_H

#include "swiftUsd/defines.h"

#include <pxr/usd/sdf/types.h>
#include <pxr/usd/usdGeom/mesh.h>
#include <pxr/usd/usdShade/material.h>
#include <pxr/usd/usdShade/shader.h>
#include <pxr/base/gf/vec3f.h>

namespace Overlay {

/// Creates or updates a float input on the given shader and sets its value.
/// Returns `true` if the value was authored successfully.
bool UsdShadeShaderSetInputFloat(
    const pxr::UsdShadeShader &shader,
    const pxr::TfToken &inputName,
    float value);

/// Creates or updates a bool input on the given shader and sets its value.
/// Returns `true` if the value was authored successfully.
bool UsdShadeShaderSetInputBool(
    const pxr::UsdShadeShader &shader,
    const pxr::TfToken &inputName,
    bool value);

/// Creates or updates a color input on the given shader and sets its value.
/// Returns `true` if the value was authored successfully.
bool UsdShadeShaderSetInputColor3f(
    const pxr::UsdShadeShader &shader,
    const pxr::TfToken &inputName,
    const pxr::GfVec3f &value);

/// Creates or updates a token input on the given shader and sets its value.
bool UsdShadeShaderSetInputToken(
    const pxr::UsdShadeShader &shader,
    const pxr::TfToken &inputName,
    const pxr::TfToken &value);

/// Creates or updates an asset input on the given shader and sets its value.
bool UsdShadeShaderSetInputAsset(
    const pxr::UsdShadeShader &shader,
    const pxr::TfToken &inputName,
    const pxr::SdfAssetPath &value);

/// Creates or updates an input on \p shader and connects it to the specified
/// output on \p sourceShader.
bool UsdShadeShaderConnectInputToShaderOutput(
    const pxr::UsdShadeShader &shader,
    const pxr::TfToken &inputName,
    const pxr::SdfValueTypeName &inputType,
    const pxr::UsdShadeShader &sourceShader,
    const pxr::TfToken &sourceOutputName,
    const pxr::SdfValueTypeName &sourceType);

/// Creates (if necessary) the surface output for the given material in the
/// provided render context and connects it to the supplied shader's surface
/// output. Returns `true` if the connection was authored successfully.
bool UsdShadeMaterialBindSurfaceOutput(
    const pxr::UsdShadeMaterial &material,
    const pxr::UsdShadeShader &shader,
    const pxr::TfToken &renderContext);

} // namespace Overlay

#endif /* SWIFTUSD_WRAPPERS_USDSHADESHADERWRAPPER_H */
