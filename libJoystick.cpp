#include <jni.h>
#include <cmath>
#include <ctime>
#include <android/log.h>

#define LOG_TAG "NDK_LIB"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)

struct UIButton {
    float x, y, width, height;
    bool IsClicked(float tx, float ty) {
        return (tx >= x && tx <= x + width && ty >= y && ty <= y + height);
    }
};

struct FastJoystick {
    float moveX = 0, moveY = 0;
    const float maxRadius = 100.0f;

    void UpdateDirection(float tx, float ty, float cx, float cy) {
        float dx = tx - cx;
        float dy = ty - cy;
        float dist = sqrtf(dx * dx + dy * dy);
        float div = (dist > maxRadius) ? dist : maxRadius;
        moveX = dx / div;
        moveY = dy / div;
    }

    void Reset() { moveX = moveY = 0; }
};

struct AttackSystem {
    int stack = 0;
    float lastTime = 0;

    float Damage(float base, float now) {
        if (now - lastTime > 1.5f) stack = 0;
        float dmg = base + stack * 10;
        if (stack >= 10 && rand() % 2 == 0) {
            dmg *= 2;
            LOGI("CRITICAL");
        }
        return dmg;
    }
};

class PlayerController {
    FastJoystick joy;
    AttackSystem atk;
    UIButton btn{1000, 500, 200, 200};
    float time = 0;

public:
    void Touch(float x, float y, bool down) {
        if (!down) { joy.Reset(); return; }
        if (x < 640) joy.UpdateDirection(x, y, 200, 800);
        else if (btn.IsClicked(x, y)) Attack();
    }

    void Attack() {
        atk.lastTime = time;
        if (atk.stack < 15) atk.stack++;
        float d = atk.Damage(100, time);
        LOGI("Damage %.1f Stack %d", d, atk.stack);
    }

    void Update(float dt) { time += dt; }
};

static PlayerController player;

extern "C"
JNIEXPORT void JNICALL
Java_com_example_test_NativeLib_tick(JNIEnv*, jobject, jfloat dt) {
    player.Update(dt);
}

extern "C"
JNIEXPORT void JNICALL
Java_com_example_test_NativeLib_touch(JNIEnv*, jobject,
                                     jfloat x, jfloat y, jboolean down) {
    player.Touch(x, y, down);
}
