#include "engine.hpp"
#include <SDL.h>
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "camera.hpp"
#include "input.hpp"
#include "window.hpp"
#include "gui.hpp"
#include "../rendering/renderer.hpp"
#include "../cl/clContext.hpp"
#include "../config/config.hpp"
#include "../event/eventBus.hpp"

CAEngine::CAEngine() = default;

CAEngine::~CAEngine() = default;

void CAEngine::init() {
	mWindow = std::make_unique<Window>("CAEngine");

    mRenderer = std::make_unique<Renderer>();
	mEventBus = std::make_unique<EventBus>();

	mGui = std::make_unique<Gui>(&**mWindow, mWindow->glContext());

	mCLContext = std::make_unique<CLContext>();
	mCLContext->createBuffer(mRenderer->vbo());
	mCLContext->createStateBuffers();
	mCLContext->createKernels();
	mCLContext->initializeStates();
	mCLContext->generatePositions();

    mCamera = std::make_unique<Camera>(glm::vec3(0.0f, 0.0f, 0.0f));
	mCamera->configure(*mEventBus);

    mIsRunning = true;
}

void CAEngine::run() {
    while (mIsRunning) {
        processInput();
        update();
        render();
    }
}

void CAEngine::processInput() {
	mIsRunning = Input::process(*mEventBus, &**mWindow, mDeltaTime);
}

void CAEngine::update() {
	const Uint32 currentTime = SDL_GetTicks();

	mDeltaTime = static_cast<float>(currentTime - mMsPreviousFrame) / 1000.0f;

	mMsPreviousFrame = currentTime;

	updateFpsCounter();

	if (mNext) {
		mCLContext->step();
		mSimulationAccumulator = 0.0f;
	    mNext = false;
	}

	if (mReset) {
		mCLContext->initializeStates();
		mCLContext->generatePositions();
		mSimulationAccumulator = 0.0f;
	    mReset = false;
	} else if (!mStop) {
		mSimulationAccumulator += mDeltaTime * mSpeed;

		constexpr float STEP_INTERVAL = 1.0f;

		while (mSimulationAccumulator >= STEP_INTERVAL) {
			mCLContext->step();
			mSimulationAccumulator -= STEP_INTERVAL;
		}
	}

    mCamera->update();
}

void CAEngine::render() {
    mWindow->clear(0.2f, 0.3f, 0.3f, 1.0f);

    const glm::mat4 view = mCamera->viewMatrix();
    const glm::mat4 projection = glm::perspective(glm::radians(ZOOM), ASPECT, ZNEAR, ZFAR);

    mRenderer->render(view, projection);
    mGui->render(mStop, mNext, mReset, mSpeed);
    mWindow->swapBuffer();
}

void CAEngine::updateFpsCounter() {
    mCurrentFrameCount++;

    mCurrentSeconds += mDeltaTime;
    double elapsedSeconds = mCurrentSeconds - mPreviousSeconds;
    // limit text updates to 4 per second
    if (elapsedSeconds > 0.25) {
        mPreviousSeconds = mCurrentSeconds;
        mFPS = mCurrentFrameCount / elapsedSeconds;
        mCurrentFrameCount = 0;
    }
}
