add_library(pyUsdGeom SHARED
    module.cpp
    wrapBackPlateAPI.cpp
    wrapBasisCurves.cpp
    wrapBBoxCache.cpp
    wrapBoundable.cpp
    wrapCamera.cpp
    wrapCapsule.cpp
    wrapCapsule_1.cpp
    wrapCone.cpp
    wrapConstraintTarget.cpp
    wrapCube.cpp
    wrapCurves.cpp
    wrapCylinder.cpp
    wrapCylinder_1.cpp
    wrapGprim.cpp
    wrapHermiteCurves.cpp
    wrapImageable.cpp
    wrapMesh.cpp
    wrapMetrics.cpp
    wrapModelAPI.cpp
    wrapMotionAPI.cpp
    wrapNurbsCurves.cpp
    wrapNurbsPatch.cpp
    wrapPlane.cpp
    wrapPointBased.cpp
    wrapPointInstancer.cpp
    wrapPoints.cpp
    wrapPrimvar.cpp
    wrapPrimvarsAPI.cpp
    wrapScope.cpp
    wrapSphere.cpp
    wrapSubset.cpp
    wrapTetMesh.cpp
    wrapTokens.cpp
    wrapVisibilityAPI.cpp
    wrapXform.cpp
    wrapXformable.cpp
    wrapXformCache.cpp
    wrapXformCommonAPI.cpp
    wrapXformOp.cpp
)

set_target_properties(pyUsdGeom
    PROPERTIES
        PREFIX ""
        OUTPUT_NAME _usdGeom
        RUNTIME_OUTPUT_DIRECTORY "$<CONFIG>/pxr/UsdGeom"
        LIBRARY_OUTPUT_DIRECTORY "$<CONFIG>/pxr/UsdGeom"
        ARCHIVE_OUTPUT_DIRECTORY "$<CONFIG>/pxr/UsdGeom"
        POSITION_INDEPENDENT_CODE ON
)

target_include_directories(pyUsdGeom
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_link_libraries(pyUsdGeom
    PUBLIC
        usdGeom
        pxr::boost-python
)

if(NOT WIN32)
    set(_rpath_prefix "$ORIGIN")
    if(APPLE)
        set(_rpath_prefix "@loader_path")
    endif()

    if(SKBUILD)
        set(_pyUsdGeom_rpath "${_rpath_prefix}/../.libs")
    else()
        file(RELATIVE_PATH _pyUsdGeom_libdir_rel
            "${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/UsdGeom"
            "${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_LIBDIR}"
        )
        set(_pyUsdGeom_rpath "${_rpath_prefix}/${_pyUsdGeom_libdir_rel}")
    endif()

    set_target_properties(pyUsdGeom PROPERTIES INSTALL_RPATH "${_pyUsdGeom_rpath}")
    if(NOT SKBUILD)
        set_target_properties(pyUsdGeom PROPERTIES INSTALL_RPATH_USE_LINK_PATH TRUE)
    endif()
endif()

if(WIN32)
    set_target_properties(pyUsdGeom PROPERTIES SUFFIX ".pyd")
elseif(APPLE)
    set_target_properties(pyUsdGeom PROPERTIES SUFFIX ".so")
endif()

if(MSVC)
    target_compile_options(pyUsdGeom PRIVATE /bigobj)
endif()

target_compile_definitions(
    pyUsdGeom
    PRIVATE
        BOOST_BIND_GLOBAL_PLACEHOLDERS
        BOOST_PYTHON_NO_PY_SIGNATURES
        MFB_PACKAGE_MODULE=UsdGeom
        MFB_PACKAGE_NAME=usdGeom
        MFB_ALT_PACKAGE_NAME=usdGeom
)

file(
    GENERATE
    OUTPUT "$<TARGET_FILE_DIR:pyUsdGeom>/__init__.py"
    INPUT "__init__.py"
)

install(
    TARGETS pyUsdGeom EXPORT ${PROJECT_NAME}
    LIBRARY DESTINATION ${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/UsdGeom
    RUNTIME DESTINATION ${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/UsdGeom
)
install(
    FILES __init__.py
    DESTINATION ${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/UsdGeom
)
