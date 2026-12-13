// Copyright 2016 Pixar
//
// Licensed under the terms set forth in the LICENSE.txt file available at
// https://openusd.org/license.
//
////////////////////////////////////////////////////////////////////////

#include <pxr/usdGeom/pxr.h>
#include <pxr/tf/registryManager.h>
#include <pxr/tf/scriptModuleLoader.h>
#include <pxr/tf/token.h>

#include <vector>

USDGEOM_NAMESPACE_OPEN_SCOPE

TF_REGISTRY_FUNCTION(TfScriptModuleLoader) {
    // List of direct dependencies for this library.
    const std::vector<TfToken> reqs = {
        TfToken("js"),
        TfToken("tf"),
        TfToken("plug"),
        TfToken("vt"),
        TfToken("sdf"),
        TfToken("trace"),
        TfToken("usd"),
        TfToken("work"),
        TfToken("boost-python")
    };
    TfScriptModuleLoader::GetInstance().
        RegisterLibrary(TfToken("usdGeom"), TfToken("pxr.UsdGeom"), reqs);
}

USDGEOM_NAMESPACE_CLOSE_SCOPE
