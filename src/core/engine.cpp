#include "engine.hpp"
#include <SDL.h>
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "camera.hpp"
#include "input.hpp"
#include "../renderer/renderer.hpp"
#include "../cl/clContext.hpp"

CAEngine::CAEngine() = default;

CAEngine::~CAEngine() = default;

void CAEngine::init() {
    mRenderer = std::make_unique<Renderer>();

	mCLContext = std::make_unique<CLContext>();
	mCLContext->createBuffer(mRenderer->vbo());
	mCLContext->createStateBuffers();
	mCLContext->createKernels();
	mCLContext->initializeStates();
	mCLContext->generatePositions();

    mCamera = std::make_unique<Camera>(glm::vec3(0.0f, 0.0f, 0.0f));

    mInput = std::make_unique<Input>();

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
    mInput->process(*mCamera, mRenderer->window()->nativeHandle(), mDeltaTime, mIsRunning);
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

    mRenderer->gui()->setFPS(mFPS);

    mCamera->update();
}

void CAEngine::render() {
    mRenderer->clear(0.2f, 0.3f, 0.3f, 1.0f);

    const glm::mat4 view = mCamera->getViewMatrix();
    const glm::mat4 projection = glm::perspective(glm::radians(mCamera->getZoom()), ASPECT, ZNEAR, ZFAR);

    mRenderer->render(view, projection);
    mRenderer->gui()->render(mStop, mNext, mReset, mSpeed);
    mRenderer->window()->swapBuffer();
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
