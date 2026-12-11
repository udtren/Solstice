########### next target ###############

kis_add_test(test_animated_transform_parameters.cpp
    LINK_LIBRARIES kritatooltransform_static kritaui kritaimage kritatestsdk)

krita_add_broken_unit_test(TransformStrokeStrategyTest.cpp
    ../../../../sdk/tests/stroke_testing_utils.cpp
    TEST_NAME TransformStrokeStrategyTest
    LINK_LIBRARIES kritatooltransform_static kritaui kritaimage kritatestsdk)

# Transform Tool stroke start on a real document, opt-in (Solstice)
kis_add_test(KisTransformStartBenchmark.cpp
    LINK_LIBRARIES kritatooltransform_static kritaui kritalibkra kritaimage kritatestsdk)
