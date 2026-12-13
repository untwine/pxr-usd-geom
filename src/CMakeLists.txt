configure_file(
    pxr/usdGeom/pxr.h.in
    ${CMAKE_CURRENT_BINARY_DIR}/pxr/usdGeom/pxr.h
    @ONLY
)

add_library(usdGeom
    pxr/usdGeom/backPlateAPI.cpp
    pxr/usdGeom/basisCurves.cpp
    pxr/usdGeom/bboxCache.cpp
    pxr/usdGeom/boundable.cpp
    pxr/usdGeom/boundableComputeExtent.cpp
    pxr/usdGeom/camera.cpp
    pxr/usdGeom/capsule.cpp
    pxr/usdGeom/capsule_1.cpp
    pxr/usdGeom/cone.cpp
    pxr/usdGeom/constraintTarget.cpp
    pxr/usdGeom/cube.cpp
    pxr/usdGeom/curves.cpp
    pxr/usdGeom/cylinder.cpp
    pxr/usdGeom/cylinder_1.cpp
    pxr/usdGeom/debugCodes.cpp
    pxr/usdGeom/gprim.cpp
    pxr/usdGeom/hermiteCurves.cpp
    pxr/usdGeom/imageable.cpp
    pxr/usdGeom/mesh.cpp
    pxr/usdGeom/metrics.cpp
    pxr/usdGeom/modelAPI.cpp
    pxr/usdGeom/motionAPI.cpp
    pxr/usdGeom/nurbsCurves.cpp
    pxr/usdGeom/nurbsPatch.cpp
    pxr/usdGeom/plane.cpp
    pxr/usdGeom/pointBased.cpp
    pxr/usdGeom/pointInstancer.cpp
    pxr/usdGeom/points.cpp
    pxr/usdGeom/primvar.cpp
    pxr/usdGeom/primvarsAPI.cpp
    pxr/usdGeom/samplingUtils.cpp
    pxr/usdGeom/scope.cpp
    pxr/usdGeom/sphere.cpp
    pxr/usdGeom/subset.cpp
    pxr/usdGeom/tetMesh.cpp
    pxr/usdGeom/tokens.cpp
    pxr/usdGeom/visibilityAPI.cpp
    pxr/usdGeom/xform.cpp
    pxr/usdGeom/xformable.cpp
    pxr/usdGeom/xformCache.cpp
    pxr/usdGeom/xformCommonAPI.cpp
    pxr/usdGeom/xformOp.cpp
)

target_include_directories(usdGeom
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

# Compile features can only raise the effective standard, so this can't be
# undercut by a toolchain file that pre-sets CMAKE_CXX_STANDARD lower.
target_compile_features(usdGeom PUBLIC cxx_std_17)

target_link_libraries(usdGeom
    PUBLIC
        pxr::js
        pxr::tf
        pxr::plug
        pxr::vt
        pxr::sdf
        pxr::trace
        pxr::usd
        pxr::work
        TBB::tbb
)

if(SKBUILD AND APPLE)
    set_target_properties(usdGeom PROPERTIES INSTALL_RPATH "@loader_path")
elseif(SKBUILD AND NOT WIN32)
    set_target_properties(usdGeom PROPERTIES INSTALL_RPATH "$ORIGIN")
elseif(NOT WIN32)
    set_target_properties(usdGeom PROPERTIES INSTALL_RPATH_USE_LINK_PATH TRUE)
endif()

if(BUILD_PYTHON_BINDINGS)
    target_sources(usdGeom
        PRIVATE
            pxr/usdGeom/moduleDeps.cpp
    )

    target_link_libraries(usdGeom
        PUBLIC
            pxr::boost-python
    )

    add_subdirectory(python)
endif()

if (ENABLE_PRECOMPILED_HEADERS)
    target_precompile_headers(usdGeom
        PRIVATE
            pxr/usdGeom/pch.h
    )
endif()

if(MSVC)
    target_compile_options(usdGeom PRIVATE /bigobj)
endif()

set_target_properties(usdGeom
    PROPERTIES
        POSITION_INDEPENDENT_CODE ON
        OUTPUT_NAME "PxrUsdGeom"
)

target_compile_definitions(usdGeom
    PRIVATE
        USDGEOM_EXPORTS=1
        MFB_PACKAGE_MODULE=UsdGeom
        MFB_PACKAGE_NAME=usdGeom
        MFB_ALT_PACKAGE_NAME=usdGeom
)

if(SKBUILD)
    set(_lib_prefix "../../.libs/")
    set(_build_dir "../pluginfo/usdGeom/resources")
else()
    set(_lib_prefix "../../")
    set(_build_dir "usd/usdGeom/resources")
endif()

set(PLUG_INFO_LIBRARY_PATH "${_lib_prefix}$<TARGET_FILE_NAME:usdGeom>")
configure_file(pxr/usdGeom/plugInfo.json plugInfo.json @ONLY)

file(
    GENERATE
    OUTPUT "$<TARGET_FILE_DIR:usdGeom>/usd/usdGeom/resources/plugInfo_$<CONFIG>.json"
    INPUT "${CMAKE_CURRENT_BINARY_DIR}/plugInfo.json"
)

# The schema registry reads generatedSchema.usda next to plugInfo.json.
add_custom_command(TARGET usdGeom POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/pxr/usdGeom/generatedSchema.usda"
        "$<TARGET_FILE_DIR:usdGeom>/usd/usdGeom/resources/generatedSchema.usda"
)

install(
    FILES "$<TARGET_FILE_DIR:usdGeom>/usd/usdGeom/resources/plugInfo_$<CONFIG>.json"
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/${_build_dir}"
    RENAME plugInfo.json
)

install(
    FILES pxr/usdGeom/generatedSchema.usda
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/${_build_dir}"
)

install(
    FILES pxr/usdGeom/schema.usda
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/${_build_dir}/usdGeom"
)

target_sources(usdGeom
    PUBLIC
        FILE_SET public_headers
        TYPE HEADERS
        BASE_DIRS
            ${CMAKE_CURRENT_SOURCE_DIR}
            ${CMAKE_CURRENT_BINARY_DIR}
        FILES
            ${CMAKE_CURRENT_BINARY_DIR}/pxr/usdGeom/pxr.h
            pxr/usdGeom/api.h
            pxr/usdGeom/backPlateAPI.h
            pxr/usdGeom/basisCurves.h
            pxr/usdGeom/bboxCache.h
            pxr/usdGeom/boundable.h
            pxr/usdGeom/boundableComputeExtent.h
            pxr/usdGeom/camera.h
            pxr/usdGeom/capsule.h
            pxr/usdGeom/capsule_1.h
            pxr/usdGeom/cone.h
            pxr/usdGeom/constraintTarget.h
            pxr/usdGeom/cube.h
            pxr/usdGeom/curves.h
            pxr/usdGeom/cylinder.h
            pxr/usdGeom/cylinder_1.h
            pxr/usdGeom/debugCodes.h
            pxr/usdGeom/gprim.h
            pxr/usdGeom/hermiteCurves.h
            pxr/usdGeom/imageable.h
            pxr/usdGeom/mesh.h
            pxr/usdGeom/metrics.h
            pxr/usdGeom/modelAPI.h
            pxr/usdGeom/motionAPI.h
            pxr/usdGeom/nurbsCurves.h
            pxr/usdGeom/nurbsPatch.h
            pxr/usdGeom/plane.h
            pxr/usdGeom/pointBased.h
            pxr/usdGeom/pointInstancer.h
            pxr/usdGeom/points.h
            pxr/usdGeom/primvar.h
            pxr/usdGeom/primvarsAPI.h
            pxr/usdGeom/scope.h
            pxr/usdGeom/sphere.h
            pxr/usdGeom/subset.h
            pxr/usdGeom/tetMesh.h
            pxr/usdGeom/tokens.h
            pxr/usdGeom/visibilityAPI.h
            pxr/usdGeom/xform.h
            pxr/usdGeom/xformable.h
            pxr/usdGeom/xformCache.h
            pxr/usdGeom/xformCommonAPI.h
            pxr/usdGeom/xformOp.h
)

install(
    TARGETS usdGeom EXPORT ${PROJECT_NAME}
    FILE_SET public_headers
    RUNTIME DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(EXPORT ${PROJECT_NAME}
    FILE pxr-usd-geom-targets.cmake
    NAMESPACE pxr::
    DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/cmake/pxr-usd-geom
)
