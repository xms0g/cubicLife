#pragma once
#include <memory>
#ifdef __APPLE__
#include <OpenCL/opencl.h>
#else
#include <CL/cl.h>
#endif

class CLContext;
class Camera;
class Renderer;
class EventBus;
class Window;
class Gui;
class CAEngine {
public:
    CAEngine();

    ~CAEngine();

    void init();

    void run();

private:
    void processInput();

    void update();

    void render();

    void updateFpsCounter();

    // Engine state
    bool mIsRunning{false};
    bool mStop{true};
    bool mNext{false};
    bool mReset{false};
    int mSpeed{1};

    // Frame
    double mPreviousSeconds{0.0};
    double mCurrentSeconds{0.0};
    uint32_t mCurrentFrameCount{0};
    uint32_t mFPS{0};

    std::unique_ptr<Camera> mCamera;
	std::unique_ptr<EventBus> mEventBus;
    std::unique_ptr<Renderer> mRenderer;
	std::unique_ptr<Window> mWindow;
	std::unique_ptr<Gui> mGui;
	std::unique_ptr<CLContext> mCLContext;

	float mSimulationAccumulator = 0.0f;
    float mDeltaTime{};
    uint32_t mMsPreviousFrame{0};
};
