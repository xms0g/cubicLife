#include "clContext.hpp"
#include <format>
#include <array>
#include <stdexcept>
#include <OpenGL/OpenGL.h>
#include "glad/glad.h"
#include "../io/filesystem.hpp"
#include "../config/config.hpp"

#define CHECK_ERR(rc, sc, msg) do { \
	if (rc != CL_SUCCESS || sc) { \
		throw std::runtime_error(std::format("OpenCL error: {} - {}", rc, msg)); \
	} \
	} while (0)

static constexpr size_t globalSize = CELL_COUNT;

CLContext::CLContext() {
	const CGLContextObj glContext = CGLGetCurrentContext();
	CHECK_ERR(false, !glContext, "No current CGL context!");

	CGLShareGroupObj shareGroup = CGLGetShareGroup(glContext);
	CHECK_ERR(false, !shareGroup, "No current CGL share group!");

	const cl_context_properties properties[] = {
		CL_CONTEXT_PROPERTY_USE_CGL_SHAREGROUP_APPLE,
		reinterpret_cast<cl_context_properties>(shareGroup),
		0
	};

	cl_uint platformCount{0};
	cl_uint deviceCount{0};

	cl_int err = clGetPlatformIDs(1, &mPlatform, &platformCount);
	CHECK_ERR(err, false, "Failed to get OpenCL platform");

	err = clGetDeviceIDs(mPlatform, CL_DEVICE_TYPE_GPU, 1, &mDevice, &deviceCount);
	CHECK_ERR(err, false, "Failed to get OpenCL device");

	mContext = clCreateContext(properties, 0, &mDevice, nullptr, nullptr, &err);
	CHECK_ERR(err, !mContext, "Failed to create OpenCL context");

	mQueue = clCreateCommandQueue(mContext, mDevice, 0, &err);
	CHECK_ERR(err, false, "Failed to create OpenCL command queue");
}

CLContext::~CLContext() {
	clReleaseKernel(mUpdateKernel);
	clReleaseKernel(mInitKernel);
	clReleaseKernel(mWritePositionsKernel);
	clReleaseDevice(mDevice);
	clReleaseContext(mContext);
	clReleaseCommandQueue(mQueue);
	clReleaseMemObject(mCLBuffer);
	clReleaseMemObject(mStateBuffers[0]);
	clReleaseMemObject(mStateBuffers[1]);
}

void CLContext::createBuffer(const GLuint vbo) {
	// Create OpenCL object from the OpenGL buffer
	cl_int err = CL_SUCCESS;
	mCLBuffer = clCreateFromGLBuffer(mContext, CL_MEM_WRITE_ONLY, vbo, &err);

	if (err != CL_SUCCESS || !mCLBuffer) {
		glDeleteBuffers(1, &vbo);
		throw std::runtime_error(std::format("clCreateFromGLBuffer failed: {}", err));
	}
}

void CLContext::createStateBuffers() {
	cl_int err = CL_SUCCESS;

	mStateBuffers[0] = clCreateBuffer(mContext,CL_MEM_READ_WRITE, CELL_COUNT * sizeof(cl_uchar), nullptr, &err);
	CHECK_ERR(err, false, "Failed to create state buffer 0");

	mStateBuffers[1] = clCreateBuffer(mContext,CL_MEM_READ_WRITE, CELL_COUNT * sizeof(cl_uchar), nullptr, &err);
	CHECK_ERR(err, false, "Failed to create state buffer 1");

	mCurrentStateBuffer = 0;

	// initialize state buffers
	constexpr std::array<cl_uchar, CELL_COUNT> states = {};

	clEnqueueWriteBuffer(
		mQueue,
		mStateBuffers[0],
		CL_TRUE,
		0,
		states.size() * sizeof(cl_uchar),
		states.data(),
		0, nullptr, nullptr
	);

	clEnqueueWriteBuffer(
		mQueue,
		mStateBuffers[1],
		CL_TRUE,
		0,
		states.size() * sizeof(cl_uchar),
		states.data(),
		0, nullptr, nullptr
	);
}

void CLContext::generatePositions() const {
	const cl_mem current = mStateBuffers[mCurrentStateBuffer];

	cl_int err = clEnqueueAcquireGLObjects(mQueue, 1, &mCLBuffer, 0, nullptr, nullptr);
	CHECK_ERR(err, false, "Failed to acquire GL buffer");

	err = clSetKernelArg(mWritePositionsKernel, 0, sizeof(cl_mem), &current);
	err |= clSetKernelArg(mWritePositionsKernel, 1, sizeof(cl_mem), &mCLBuffer);
	CHECK_ERR(err, false, "Failed to set kernel arguments");

	err = clEnqueueNDRangeKernel(
		mQueue,
		mWritePositionsKernel,
		1,
		nullptr,
		&globalSize,
		nullptr,
		0, nullptr, nullptr
	);
	CHECK_ERR(err, false, "Position generation failed");

	err = clEnqueueReleaseGLObjects(mQueue, 1, &mCLBuffer, 0, nullptr, nullptr);
	CHECK_ERR(err, false, "Failed to release GL buffer");

	clFinish(mQueue);
}

void CLContext::createKernels() {
	mInitKernel = createKernel("shaders/life.cl", "initializeCells");
	mUpdateKernel = createKernel("shaders/life.cl", "updateCells");
	mWritePositionsKernel = createKernel("shaders/life.cl", "writePositions");
}

void CLContext::initializeStates() {
	cl_int err = clSetKernelArg(mInitKernel, 0, sizeof(cl_mem), &mStateBuffers[0]);
	CHECK_ERR(err, false, "Failed to set kernel arguments");

	err = clEnqueueNDRangeKernel(mQueue, mInitKernel, 1, nullptr, &globalSize, nullptr, 0, nullptr, nullptr);
	CHECK_ERR(err, false, "Failed to execute initialization kernel");

	clFinish(mQueue);

	mCurrentStateBuffer = 0;
}

void CLContext::step() {
	const cl_mem current = mStateBuffers[mCurrentStateBuffer];
	const cl_mem next = mStateBuffers[1 - mCurrentStateBuffer];

	// Update cellular automaton.
	cl_int err = clSetKernelArg(mUpdateKernel, 0, sizeof(cl_mem), &current);
	err |= clSetKernelArg(mUpdateKernel, 1, sizeof(cl_mem), &next);
	CHECK_ERR(err, false, "Failed to set update kernel arguments");

	err = clEnqueueNDRangeKernel(mQueue, mUpdateKernel, 1, nullptr, &globalSize, nullptr, 0, nullptr, nullptr);
	CHECK_ERR(err, false, "Failed to execute update kernel");

	// The next generation becomes the current generation.
	mCurrentStateBuffer = 1 - mCurrentStateBuffer;

	// Generate rendering positions.
	const cl_mem updatedState = mStateBuffers[mCurrentStateBuffer];

	err = clEnqueueAcquireGLObjects(mQueue, 1, &mCLBuffer, 0, nullptr, nullptr);
	CHECK_ERR(err, false, "Failed to acquire GL buffer");

	err = clSetKernelArg(mWritePositionsKernel, 0, sizeof(cl_mem), &updatedState);
	err |= clSetKernelArg(mWritePositionsKernel, 1, sizeof(cl_mem), &mCLBuffer);
	CHECK_ERR(err, false, "Failed to set kernel arguments");

	err = clEnqueueNDRangeKernel(mQueue, mWritePositionsKernel, 1, nullptr, &globalSize, nullptr, 0, nullptr, nullptr);
	CHECK_ERR(err, false, "Failed to generate positions");

	err = clEnqueueReleaseGLObjects(mQueue, 1, &mCLBuffer, 0, nullptr, nullptr);
	CHECK_ERR(err, false, "Failed to release GL buffer");

	clFinish(mQueue);
}

cl_kernel CLContext::createKernel(const std::string_view kpath, const std::string_view kname) const {
	const std::string source = fs::readFile(kpath);
	const char* source_str = source.c_str();
	const size_t source_size = source.size();
	cl_int err = CL_SUCCESS;

	const cl_program program = clCreateProgramWithSource(mContext, 1, &source_str, &source_size, &err);
	CHECK_ERR(err, false, "Failed to create program");

	err = clBuildProgram(program, 0, nullptr, nullptr, nullptr, nullptr);
	if (err != CL_SUCCESS) {
		// Determine the size of the log
		size_t log_size;
		clGetProgramBuildInfo(program, mDevice, CL_PROGRAM_BUILD_LOG, 0, nullptr, &log_size);
		// Allocate memory for the log
		std::string log;
		log.resize(log_size);
		// Get the log
		clGetProgramBuildInfo(program, mDevice, CL_PROGRAM_BUILD_LOG, log_size, log.data(), nullptr);
		// Print the log
		throw std::runtime_error(std::format("clBuildProgram failed: {}", log));
	}

	const cl_kernel kernel = clCreateKernel(program, kname.data(), &err);
	clReleaseProgram(program);
	CHECK_ERR(err, false, "Failed to create kernel");

	return kernel;
}
