#include "face_emotion_recognition.hpp"

// Liên kết với file nhị phân được nạp vào Flash qua CMake
extern const uint8_t face_emotion_espdl[] asm("_binary_face_emotion_espdl_start");
static const char *path = (const char *)face_emotion_espdl;

namespace face_emotion {

Emotion::Emotion(const char *model_name) {
    [cite_start]  // Load model từ FLASH_RODATA (vị trí số 0) [cite: 5, 6]
        m_model = new dl::Model(path, model_name,
                                fbs::model_location_type_t::MODEL_LOCATION_FLASH_RODATA);
    m_model->minimize();

    /**
     * Cấu hình Preprocessor:
     * Mean = {0}, Std = {255} => (Pixel - 0) / 255 = [0, 1]
     * DL_IMAGE_CAP_GRAY: Chế độ ảnh xám 1 kênh
     */
    m_image_preprocessor = new dl::image::ImagePreprocessor(m_model, {0}, {255}, DL_IMAGE_CAP_GRAY);

    // Khởi tạo softmax để lấy xác suất nếu model ONNX của bạn chưa có lớp này
    m_softmax = new dl::layer::Softmax();
}

Emotion::~Emotion() {
    delete m_image_preprocessor;
    delete m_softmax;
}

float *Emotion::predict(dl::TensorBase *input_tensor) {
    // Chạy tiền xử lý (Resize/Scale)
    m_image_preprocessor->preprocess(input_tensor);

    // Chạy mô hình
    this->m_model->run();

    // Lấy kết quả đầu ra
    dl::TensorBase *output = m_model->get_output();

    // Áp dụng Softmax nếu cần (hoặc trả về trực tiếp nếu model đã có Softmax)
    return (float *)output->get_element_ptr();
}

}  // namespace face_emotion