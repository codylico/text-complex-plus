cmake_minimum_required(VERSION 3.12)
option(TCMPLX_ACCESS_P_BUILD_TESTS "build some tests" ON)

if (TCMPLX_ACCESS_P_BUILD_TESTS)

# Check that public headers compile and implementation files reject direct
# includes, using a separate CMake project so failures are expected tests.
set(txx_generator_args -G "${CMAKE_GENERATOR}")
if (CMAKE_GENERATOR_PLATFORM)
  list(APPEND txx_generator_args -A "${CMAKE_GENERATOR_PLATFORM}")
endif ()
if (CMAKE_GENERATOR_TOOLSET)
  list(APPEND txx_generator_args -T "${CMAKE_GENERATOR_TOOLSET}")
endif ()
file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/txx_includes")
add_test(NAME tcmplx_accessP::test_txx_includes
  COMMAND "${CMAKE_COMMAND}" ${txx_generator_args}
    "-DCMAKE_CXX_COMPILER=${CMAKE_CXX_COMPILER}"
    "${CMAKE_CURRENT_SOURCE_DIR}/txx_includes"
  WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/txx_includes")

add_subdirectory(reedkiln)
add_library(tcmplx_accessP_testfont STATIC
  testfont.cpp testfont.hpp)
target_link_libraries(tcmplx_accessP_testfont
  tcmplx_access_plus mmaptwo_plus reedkiln)
target_include_directories(tcmplx_accessP_testfont
    PRIVATE "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../deps>")
target_compile_features(tcmplx_accessP_testfont
  PUBLIC cxx_strong_enums)

#BEGIN API test
  add_executable(tcmplx_accessP_test_api tca_api.cpp)
  target_link_libraries(tcmplx_accessP_test_api tcmplx_access_plus)
  add_test(NAME tcmplx_accessP::test_api COMMAND tcmplx_accessP_test_api)
#END   API test

#BEGIN Util test
  add_executable(tcmplx_accessP_test_util tca_util.cpp)
  target_link_libraries(tcmplx_accessP_test_util
    tcmplx_accessP_testfont tcmplx_access_plus)
  add_test(NAME tcmplx_accessP::test_util COMMAND tcmplx_accessP_test_util)
#END   Util test

#BEGIN OffTable test
  add_executable(tcmplx_accessP_test_offtable tca_offtable.cpp)
  target_link_libraries(tcmplx_accessP_test_offtable
    tcmplx_accessP_testfont tcmplx_access_plus reedkiln)
  add_test(NAME tcmplx_accessP::test_offtable COMMAND tcmplx_accessP_test_offtable)
#END   OffTable test

#BEGIN Woff2 test
  add_executable(tcmplx_accessP_test_woff2 tca_woff2.cpp)
  target_link_libraries(tcmplx_accessP_test_woff2
    tcmplx_accessP_testfont reedkiln tcmplx_access_plus)
  target_include_directories(tcmplx_accessP_test_woff2
    PRIVATE "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../deps>")
  add_test(NAME tcmplx_accessP::test_woff2 COMMAND tcmplx_accessP_test_woff2)
#END   Woff2 test

#BEGIN Seq test
  add_executable(tcmplx_accessP_test_seq tca_seq.cpp)
  target_link_libraries(tcmplx_accessP_test_seq
    tcmplx_accessP_testfont reedkiln tcmplx_access_plus mmaptwo_plus)
  target_include_directories(tcmplx_accessP_test_seq
    PRIVATE "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../deps>")
  add_test(NAME tcmplx_accessP::test_seq COMMAND tcmplx_accessP_test_seq)
#END   Seq test

#BEGIN FixList test
  add_executable(tcmplx_accessP_test_fixlist tca_fixlist.cpp)
  target_link_libraries(tcmplx_accessP_test_fixlist
    tcmplx_accessP_testfont reedkiln tcmplx_access_plus mmaptwo_plus)
  add_test(NAME tcmplx_accessP::test_fixlist COMMAND tcmplx_accessP_test_fixlist)
#END   FixList test

#BEGIN RingDist test
  add_executable(tcmplx_accessP_test_ringdist tca_ringdist.cpp)
  target_link_libraries(tcmplx_accessP_test_ringdist
    tcmplx_accessP_testfont tcmplx_access_plus reedkiln)
  add_test(NAME tcmplx_accessP::test_ringdist COMMAND tcmplx_accessP_test_ringdist)
#END   RingDist test

#BEGIN InsCopy test
  add_executable(tcmplx_accessP_test_inscopy tca_inscopy.cpp)
  target_link_libraries(tcmplx_accessP_test_inscopy
    tcmplx_accessP_testfont reedkiln tcmplx_access_plus)
  add_test(NAME tcmplx_accessP::test_inscopy COMMAND tcmplx_accessP_test_inscopy)
#END   InsCopy test

#BEGIN CtxtMap test
  add_executable(tcmplx_accessP_test_ctxtmap tca_ctxtmap.cpp)
  target_link_libraries(tcmplx_accessP_test_ctxtmap
    tcmplx_accessP_testfont reedkiln tcmplx_access_plus)
  add_test(NAME tcmplx_accessP::test_ctxtmap COMMAND tcmplx_accessP_test_ctxtmap)
#END   CtxtMap test

#BEGIN BDict test
  add_executable(tcmplx_accessP_test_bdict tca_bdict.cpp)
  target_link_libraries(tcmplx_accessP_test_bdict
    tcmplx_accessP_testfont reedkiln tcmplx_access_plus)
  add_test(NAME tcmplx_accessP::test_bdict COMMAND tcmplx_accessP_test_bdict)
#END   BDict test

#BEGIN ZUtil test
  add_executable(tcmplx_accessP_test_zutil tca_zutil.cpp)
  target_link_libraries(tcmplx_accessP_test_zutil
    tcmplx_accessP_testfont tcmplx_access_plus reedkiln)
  add_test(NAME tcmplx_accessP::test_zutil COMMAND tcmplx_accessP_test_zutil)
#END   ZUtil test

#BEGIN RingSlide test
  add_executable(tcmplx_accessP_test_ringslide tca_ringslide.cpp)
  target_link_libraries(tcmplx_accessP_test_ringslide
    tcmplx_accessP_testfont tcmplx_access_plus reedkiln)
  add_test(NAME tcmplx_accessP::test_ringslide COMMAND tcmplx_accessP_test_ringslide)
#END   RingSlide test

#BEGIN HashChain test
  add_executable(tcmplx_accessP_test_hashchain tca_hashchain.cpp)
  target_link_libraries(tcmplx_accessP_test_hashchain
    tcmplx_accessP_testfont reedkiln tcmplx_access_plus)
  add_test(NAME tcmplx_accessP::test_hashchain COMMAND tcmplx_accessP_test_hashchain)
#END   HashChain test

#BEGIN BlockBuf test
  add_executable(tcmplx_accessP_test_blockbuf tca_blockbuf.cpp)
  target_link_libraries(tcmplx_accessP_test_blockbuf
    tcmplx_accessP_testfont reedkiln tcmplx_access_plus)
  add_test(NAME tcmplx_accessP::test_blockbuf COMMAND tcmplx_accessP_test_blockbuf)
#END   BlockBuf test

#BEGIN ZCvt test
  add_executable(tcmplx_accessP_test_zcvt tca_zcvt.cpp)
  target_link_libraries(tcmplx_accessP_test_zcvt
    tcmplx_accessP_testfont reedkiln tcmplx_access_plus)
  add_test(NAME tcmplx_accessP::test_zcvt COMMAND tcmplx_accessP_test_zcvt)
#END   ZCvt test

#BEGIN BrMeta test
  add_executable(tcmplx_accessP_test_brmeta tca_brmeta.cpp)
  target_link_libraries(tcmplx_accessP_test_brmeta
    tcmplx_accessP_testfont reedkiln tcmplx_access_plus)
  add_test(NAME tcmplx_accessP::test_brmeta COMMAND tcmplx_accessP_test_brmeta)
#END   BrMeta test

#BEGIN BrCvt test
  add_executable(tcmplx_accessP_test_brcvt tca_brcvt.cpp)
  target_link_libraries(tcmplx_accessP_test_brcvt
    tcmplx_accessP_testfont reedkiln tcmplx_access_plus)
  add_test(NAME tcmplx_accessP::test_brcvt COMMAND tcmplx_accessP_test_brcvt)
#END   BrCvt test

#BEGIN CtxtSpan test
  add_executable(tcmplx_accessP_test_ctxtspan tca_ctxtspan.cpp)
  target_link_libraries(tcmplx_accessP_test_ctxtspan
    tcmplx_accessP_testfont reedkiln tcmplx_access_plus)
  add_test(NAME tcmplx_accessP::test_ctxtspan COMMAND tcmplx_accessP_test_ctxtspan)
#END   CtxtSpan test

#BEGIN GaspForest test
  add_executable(tcmplx_accessP_test_gaspvec tca_gaspvec.cpp)
  target_link_libraries(tcmplx_accessP_test_gaspvec
    tcmplx_accessP_testfont reedkiln tcmplx_access_plus)
  add_test(NAME tcmplx_accessP::test_gaspvec COMMAND tcmplx_accessP_test_gaspvec)
#END   GaspForest test
endif (TCMPLX_ACCESS_P_BUILD_TESTS)
