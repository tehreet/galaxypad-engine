// GalaxyPad persists these options. The camera consumes the host's raw right
// stick directly so camera movement does not also move the Star Pointer.
#include <petari/camera_settings.hpp>

extern "C" __attribute__((visibility("default"))) void galaxypad_engine_camera_options(
    int enabled, int speedX, int speedY, int invertX, int invertY, float deadZone) {
    namespace Camera = PetariNative::CameraSettings;
    Camera::resetInput();
    Camera::setStickResponse(speedX, speedY, deadZone);
    Camera::setInvertX(invertX != 0);
    Camera::setInvertY(invertY != 0);
    Camera::setEnabled(enabled != 0);
}

extern "C" __attribute__((visibility("default"))) void galaxypad_engine_camera_input(float x, float y, int recenter) {
    namespace Camera = PetariNative::CameraSettings;
    if (!Camera::enabled()) return;
    if (gPausedAudio.load() || !App::Events::gameStarted()) {
        Camera::resetInput();
        return;
    }
    Camera::stick(x, y);
    if (recenter) Camera::recenter();
}
