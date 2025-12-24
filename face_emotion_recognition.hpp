#pragma once

#include "dl_image_preprocessor.hpp"
#include "dl_layer_softmax.hpp"
#include "dl_model_base.hpp"
#include "esp_log.h"

namespace face_emotion {

class Emotion : public dl::Model {
private:
    dl::image::ImagePreprocessor *m_image_preprocessor;
    dl::layer::Softmax *m_softmax;

public:
    /**
     * @param model_name Tên định danh của model trong file pack espdl
     */
    Emotion(const char *model_name = "face_emotion_model");

    ~Emotion();

    /**
     * @param img Tensor ảnh đầu vào (thường là ảnh xám 48x48)
     * @return vector xác suất của các cảm xúc (Angry, Disgust, Fear, Happy, Sad, Surprise, Neutral)
     */
    float *predict(dl::TensorBase *input_tensor);
};

}  // namespace face_emotion