# [cite_start]Tìm đường dẫn esp-dl [cite: 8]
idf_build_get_property(component_targets __COMPONENT_TARGETS)
if ("___idf_espressif__esp-dl" IN_LIST component_targets)
    idf_component_get_property(espdl_dir espressif__esp-dl COMPONENT_DIR)
elseif("___idf_esp-dl" IN_LIST component_targets)
    idf_component_get_property(espdl_dir esp-dl COMPONENT_DIR)
endif()

set(cmake_dir ${espdl_dir}/fbs_loader/cmake)
include(${cmake_dir}/utilities.cmake)

# Đăng ký các file nguồn
set(src_dirs ".")
set(include_dirs ".")
set(requires esp-dl human_face_detect)

# File model đã lượng hóa của bạn (để ở thư mục models/s3/)
set(my_model_file "${COMPONENT_DIR}/models/s3/ferplus_model_pd_best.espdl")
set(packed_model "${BUILD_DIR}/espdl_models/face_emotion.espdl")

idf_component_register(SRC_DIRS ${src_dirs} INCLUDE_DIRS ${include_dirs} REQUIRES ${requires})

# [cite_start]Tạo lệnh đóng gói model (Pack) [cite: 10]
file(MAKE_DIRECTORY ${BUILD_DIR}/espdl_models)
set(pack_model_exe ${espdl_dir}/fbs_loader/pack_espdl_models.py)

add_custom_command(
    OUTPUT ${packed_model}
    COMMENT "Đang đóng gói Face Emotion Model..."
    COMMAND python ${pack_model_exe} --model_path ${my_model_file} --out_file ${packed_model}
    DEPENDS ${my_model_file}
    VERBATIM
)

# [cite_start]Thêm model vào phân vùng rodata (BINARY) [cite: 10]
target_add_aligned_binary_data(${COMPONENT_LIB} ${packed_model} BINARY)