if (WIN32)
    # Patch CMake's 'add_test' to extend the DLL search path on Windows. Use the
    # target name associated with the test, if it is also a CMake target.

    macro(add_test)
        _add_test(${ARGV})

        cmake_parse_arguments("" "" "NAME" "" ${ARGV})
        if (TARGET ${_NAME})
            set(DLL_DIRS $<TARGET_RUNTIME_DLL_DIRS:${_NAME}>)
        else()
            set(DLL_DIRS $<TARGET_RUNTIME_DLL_DIRS:pyUsdGeom>)
        endif()
        set(DLL_DIRS
            ${DLL_DIRS}
            "${onetbb_LIB_DIRS_RELEASE}"
            "${onetbb_BIN_DIRS_RELEASE}"
        )
        set_tests_properties(${_NAME}
            PROPERTIES ENVIRONMENT
            "PATH=$<JOIN:$<SHELL_PATH:${DLL_DIRS}>,\;>")
    endmacro()
endif()

# Test scripts are laid out per configuration, mirroring upstream's installed
# 'tests' directory.
set(_testDir "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>")

set(PATH_SEP $<IF:$<BOOL:${WIN32}>,$<SEMICOLON>,:>)

set(_plugins
    "$<TARGET_FILE_DIR:usdGeom>/usd/usdGeom/resources/plugInfo_$<CONFIG>.json"
    "$<TARGET_FILE_DIR:pxr::usd>/usd/usd/resources/plugInfo.json"
    "$<TARGET_FILE_DIR:pxr::sdf>/usd/sdf/resources/plugInfo.json"
    "$<TARGET_FILE_DIR:pxr::ar>/usd/ar/resources/plugInfo.json"
)

set(_pythonPath
    "$<TARGET_FILE_DIR:pxr::pyTf>/../.."
    "$<TARGET_FILE_DIR:pxr::pyGf>/../.."
    "$<TARGET_FILE_DIR:pxr::pyTrace>/../.."
    "$<TARGET_FILE_DIR:pxr::pyTs>/../.."
    "$<TARGET_FILE_DIR:pxr::pyVt>/../.."
    "$<TARGET_FILE_DIR:pxr::pyWork>/../.."
    "$<TARGET_FILE_DIR:pxr::pyPlug>/../.."
    "$<TARGET_FILE_DIR:pxr::pyAr>/../.."
    "$<TARGET_FILE_DIR:pxr::pyKind>/../.."
    "$<TARGET_FILE_DIR:pxr::pySdf>/../.."
    "$<TARGET_FILE_DIR:pxr::pyPcp>/../.."
    "$<TARGET_FILE_DIR:pxr::pyUsd>/../.."
    "$<TARGET_FILE_DIR:pyUsdGeom>/../.."
)

list(JOIN _plugins "${PATH_SEP}" _plugins)
list(JOIN _pythonPath "${PATH_SEP}" _pythonPath)

set(testWrapper
    "${Python_EXECUTABLE}"
    "${CMAKE_CURRENT_SOURCE_DIR}/testWrapper.py"
    "--env-var=PXR_PLUGINPATH_NAME=${_plugins}"
)

add_executable(testUsdGeomCreateAttribute testUsdGeomCreateAttribute.cpp)
target_link_libraries(testUsdGeomCreateAttribute PUBLIC pxr::arch pxr::sdf pxr::usd usdGeom pxr::vt)
add_test(NAME testUsdGeomCreateAttribute
    COMMAND ${testWrapper}
        "$<TARGET_FILE:testUsdGeomCreateAttribute>"
)

add_executable(testUsdGeomHasAPI testUsdGeomHasAPI.cpp)
target_link_libraries(testUsdGeomHasAPI PUBLIC pxr::usd usdGeom)
add_test(NAME testUsdGeomHasAPI
    COMMAND ${testWrapper}
        "$<TARGET_FILE:testUsdGeomHasAPI>"
)

add_executable(testUsdGeomIsA testUsdGeomIsA.cpp)
target_link_libraries(testUsdGeomIsA PUBLIC pxr::usd usdGeom)
add_test(NAME testUsdGeomIsA
    COMMAND ${testWrapper}
        "$<TARGET_FILE:testUsdGeomIsA>"
)

add_executable(testUsdGeomXformCache testUsdGeomXformCache.cpp)
target_link_libraries(testUsdGeomXformCache PUBLIC pxr::tf pxr::usd usdGeom)
add_test(NAME testUsdGeomXformCache
    COMMAND ${testWrapper}
        "$<TARGET_FILE:testUsdGeomXformCache>"
)

if(BUILD_PYTHON_BINDINGS)
    set(_scripts
        testUsdGeomBackPlateAPI.py
        testUsdGeomBasisCurves.py
        testUsdGeomBBoxCache.py
        testUsdGeomCamera.py
        testUsdGeomComputeAtTime.py
        testUsdGeomConstraintTarget.py
        testUsdGeomConsts.py
        testUsdGeomCurves.py
        testUsdGeomExtentFromPlugins.py
        testUsdGeomExtentTransform.py
        testUsdGeomImageable.py
        testUsdGeomMesh.py
        testUsdGeomMetrics.py
        testUsdGeomNoPlugLoad.py
        testUsdGeomPointInstancer.py
        testUsdGeomPrimvar.py
        testUsdGeomPurposeVisibility.py
        testUsdGeomSchemata.py
        testUsdGeomSubset.py
        testUsdGeomTetMesh.py
        testUsdGeomXformable.py
        testUsdGeomXformCommonAPI.py
    )
    foreach(_script ${_scripts})
        file(GENERATE OUTPUT "${_testDir}/${_script}" INPUT "${_script}")
    endforeach()

    list(APPEND testWrapper
        "--env-var=PYTHONPATH=${_pythonPath}"
    )

    add_test(NAME testUsdGeomBackPlateAPI
        COMMAND ${testWrapper}
            "${_testDir}/testUsdGeomBackPlateAPI.py"
    )

    add_test(NAME testUsdGeomBasisCurves
        COMMAND ${testWrapper}
            "${_testDir}/testUsdGeomBasisCurves.py"
            --testenv-dir=testUsdGeomBasisCurves
    )

    add_test(NAME testUsdGeomBBoxCache
        COMMAND ${testWrapper}
            "${_testDir}/testUsdGeomBBoxCache.py"
            --testenv-dir=testUsdGeomBBoxCache
            --env-var=TF_DEBUG=USDGEOM_BBOX
            --env-var=USD_ASSIGN_PROTOTYPES_DETERMINISTICALLY=1
    )

    add_test(NAME testUsdGeomCamera
        COMMAND ${testWrapper}
            "${_testDir}/testUsdGeomCamera.py"
            --testenv-dir=testUsdGeomCamera
    )

    add_test(NAME testUsdGeomComputeAtTime
        COMMAND ${testWrapper}
            "${_testDir}/testUsdGeomComputeAtTime.py"
            --testenv-dir=testUsdGeomComputeAtTime
    )

    add_test(NAME testUsdGeomConstraintTarget
        COMMAND ${testWrapper}
            "${_testDir}/testUsdGeomConstraintTarget.py"
    )

    add_test(NAME testUsdGeomConsts
        COMMAND ${testWrapper}
            "${_testDir}/testUsdGeomConsts.py"
            --testenv-dir=testUsdGeomConsts
    )

    add_test(NAME testUsdGeomCurves
        COMMAND ${testWrapper}
            "${_testDir}/testUsdGeomCurves.py"
    )

    add_test(NAME testUsdGeomExtentFromPlugins
        COMMAND ${testWrapper}
            "${_testDir}/testUsdGeomExtentFromPlugins.py"
            --testenv-dir=testUsdGeomExtentFromPlugins
    )

    add_test(NAME testUsdGeomExtentTransform
        COMMAND ${testWrapper}
            "${_testDir}/testUsdGeomExtentTransform.py"
            --testenv-dir=testUsdGeomExtentTransform
    )

    add_test(NAME testUsdGeomImageable
        COMMAND ${testWrapper}
            "${_testDir}/testUsdGeomImageable.py"
            --testenv-dir=testUsdGeomImageable
    )

    add_test(NAME testUsdGeomMesh
        COMMAND ${testWrapper}
            "${_testDir}/testUsdGeomMesh.py"
            --testenv-dir=testUsdGeomMesh
    )

    add_test(NAME testUsdGeomMetrics
        COMMAND ${testWrapper}
            "${_testDir}/testUsdGeomMetrics.py"
    )

    add_test(NAME testUsdGeomNoPlugLoad
        COMMAND ${testWrapper}
            "${_testDir}/testUsdGeomNoPlugLoad.py"
    )

    add_test(NAME testUsdGeomPointInstancer
        COMMAND ${testWrapper}
            "${_testDir}/testUsdGeomPointInstancer.py"
            --testenv-dir=testUsdGeomPointInstancer
    )

    add_test(NAME testUsdGeomPrimvar
        COMMAND ${testWrapper}
            "${_testDir}/testUsdGeomPrimvar.py"
    )

    add_test(NAME testUsdGeomPurposeVisibility
        COMMAND ${testWrapper}
            "${_testDir}/testUsdGeomPurposeVisibility.py"
    )

    add_test(NAME testUsdGeomSchemata
        COMMAND ${testWrapper}
            "${_testDir}/testUsdGeomSchemata.py"
    )

    add_test(NAME testUsdGeomSubset
        COMMAND ${testWrapper}
            "${_testDir}/testUsdGeomSubset.py"
            --testenv-dir=testUsdGeomSubset
    )

    add_test(NAME testUsdGeomTetMesh
        COMMAND ${testWrapper}
            "${_testDir}/testUsdGeomTetMesh.py"
            --testenv-dir=testUsdGeomTetMesh
            --diff-compare=tetMeshRH.usda
            --diff-compare=tetMeshLH.usda
    )

    add_test(NAME testUsdGeomXformable
        COMMAND ${testWrapper}
            "${_testDir}/testUsdGeomXformable.py"
    )

    add_test(NAME testUsdGeomXformCommonAPI
        COMMAND ${testWrapper}
            "${_testDir}/testUsdGeomXformCommonAPI.py"
    )
endif()
