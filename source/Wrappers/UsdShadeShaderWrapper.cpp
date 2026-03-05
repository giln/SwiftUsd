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

#include "swiftUsd/Wrappers/UsdShadeShaderWrapper.h"

#include <pxr/base/vt/value.h>
#include <pxr/usd/sdf/types.h>
#include <pxr/usd/usdShade/connectableAPI.h>
#include <pxr/usd/usdShade/tokens.h>
#include <pxr/usd/usdShade/types.h>

namespace Overlay {

static bool SetInputValue(const pxr::UsdShadeInput &input, const pxr::VtValue &value) {
    if (!input) {
        return false;
    }
    return input.Set(value);
}

bool UsdShadeShaderSetInputFloat(const pxr::UsdShadeShader &shader,
                                 const pxr::TfToken &inputName,
                                 float value) {
    pxr::UsdShadeShader &mutableShader = const_cast<pxr::UsdShadeShader &>(shader);
    auto input = mutableShader.CreateInput(inputName, pxr::SdfValueTypeNames->Float);
    return SetInputValue(input, pxr::VtValue(value));
}

bool UsdShadeShaderSetInputBool(const pxr::UsdShadeShader &shader,
                                const pxr::TfToken &inputName,
                                bool value) {
    pxr::UsdShadeShader &mutableShader = const_cast<pxr::UsdShadeShader &>(shader);
    auto input = mutableShader.CreateInput(inputName, pxr::SdfValueTypeNames->Bool);
    return SetInputValue(input, pxr::VtValue(value));
}

bool UsdShadeShaderSetInputColor3f(const pxr::UsdShadeShader &shader,
                                   const pxr::TfToken &inputName,
                                   const pxr::GfVec3f &value) {
    pxr::UsdShadeShader &mutableShader = const_cast<pxr::UsdShadeShader &>(shader);
    auto input = mutableShader.CreateInput(inputName, pxr::SdfValueTypeNames->Color3f);
    return SetInputValue(input, pxr::VtValue(value));
}

bool UsdShadeShaderSetInputToken(const pxr::UsdShadeShader &shader,
                                 const pxr::TfToken &inputName,
                                 const pxr::TfToken &value) {
    pxr::UsdShadeShader &mutableShader = const_cast<pxr::UsdShadeShader &>(shader);
    auto input = mutableShader.CreateInput(inputName, pxr::SdfValueTypeNames->Token);
    return SetInputValue(input, pxr::VtValue(value));
}

bool UsdShadeShaderSetInputAsset(const pxr::UsdShadeShader &shader,
                                 const pxr::TfToken &inputName,
                                 const pxr::SdfAssetPath &value) {
    pxr::UsdShadeShader &mutableShader = const_cast<pxr::UsdShadeShader &>(shader);
    auto input = mutableShader.CreateInput(inputName, pxr::SdfValueTypeNames->Asset);
    return SetInputValue(input, pxr::VtValue(value));
}

bool UsdShadeShaderConnectInputToShaderOutput(
    const pxr::UsdShadeShader &shader,
    const pxr::TfToken &inputName,
    const pxr::SdfValueTypeName &inputType,
    const pxr::UsdShadeShader &sourceShader,
    const pxr::TfToken &sourceOutputName,
    const pxr::SdfValueTypeName &sourceType) {
    pxr::UsdShadeShader &mutableShader = const_cast<pxr::UsdShadeShader &>(shader);
    auto input = mutableShader.CreateInput(inputName, inputType);
    if (!input) {
        return false;
    }

    pxr::UsdShadeConnectableAPI sourceConnectable(sourceShader.GetPrim());
    if (!sourceConnectable) {
        return false;
    }

    pxr::UsdShadeConnectionSourceInfo source(
        sourceConnectable,
        sourceOutputName,
        pxr::UsdShadeAttributeType::Output,
        sourceType);

    if (!source) {
        return false;
    }

    return input.ConnectToSource(source);
}

bool UsdShadeMaterialBindSurfaceOutput(const pxr::UsdShadeMaterial &material,
                                       const pxr::UsdShadeShader &shader,
                                       const pxr::TfToken &renderContext) {
    if (!material || !shader) {
        return false;
    }

    auto surfaceOutput = material.CreateSurfaceOutput(renderContext);
    if (!surfaceOutput) {
        return false;
    }

    pxr::UsdShadeConnectableAPI shaderConnectable(shader.GetPrim());
    if (!shaderConnectable) {
        return false;
    }

    pxr::UsdShadeConnectionSourceInfo surfaceSource(
        shaderConnectable,
        pxr::UsdShadeTokens->surface,
        pxr::UsdShadeAttributeType::Output,
        pxr::SdfValueTypeNames->Token);

    if (!surfaceSource) {
        return false;
    }

    return surfaceOutput.ConnectToSource(surfaceSource);
}

} // namespace Overlay
