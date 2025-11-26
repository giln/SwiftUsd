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

import Foundation
@_implementationOnly import _OpenUSD_SwiftBindingHelpers

public enum UsdUtilsUsdz {
    /// Create a USDZ package from the given asset path.
    @discardableResult
    public static func createPackage(
        assetPath: String,
        destinationPath: String,
        firstLayerName: String? = nil,
        editLayersInPlace: Bool = false
    ) -> Bool {
        withCStringTriple(assetPath,
                          destinationPath,
                          firstLayerName ?? "") { assetC, destC, firstC in
            SwiftUsdCreateUsdzPackage(assetC, destC, firstC, editLayersInPlace)
        }
    }

    /// Create an ARKit-compatible USDZ package from the given asset path.
    @discardableResult
    public static func createARKitPackage(
        assetPath: String,
        destinationPath: String,
        firstLayerName: String? = nil,
        editLayersInPlace: Bool = false
    ) -> Bool {
        withCStringTriple(assetPath,
                          destinationPath,
                          firstLayerName ?? "") { assetC, destC, firstC in
            SwiftUsdCreateARKitUsdzPackage(assetC, destC, firstC, editLayersInPlace)
        }
    }

    private static func withCStringTriple<R>(
        _ a: String,
        _ b: String,
        _ c: String,
        _ body: (UnsafePointer<CChar>, UnsafePointer<CChar>, UnsafePointer<CChar>) -> R
    ) -> R {
        return a.withCString { aPtr in
            b.withCString { bPtr in
                c.withCString { cPtr in
                    body(aPtr, bPtr, cPtr)
                }
            }
        }
    }
}
