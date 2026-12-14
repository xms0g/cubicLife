#pragma once
#include <string_view>
#include <array>
#ifdef __APPLE__
#include <OpenCL/opencl.h>
#else
#include <CL/cl.h>
#endif

class CLContext {
public:
    CLContext();

    ~CLContext();

	void createBuffer(GLuint vbo);

	void createStateBuffers();

	void generatePositions() const;

	void createKernels();

	void initializeStates() const;

	void step();

private:
	[[nodiscard]]
	cl_kernel createKernel(std::string_view kpath, std::string_view kname) const;

	cl_device_id mDevice{nullptr};
	cl_platform_id mPlatform{nullptr};
	cl_context mContext{nullptr};
	cl_command_queue mQueue{nullptr};
	cl_kernel mUpdateKernel{nullptr};
	cl_kernel mInitKernel{nullptr};
	cl_kernel mWritePositionsKernel{nullptr};

	cl_mem mCLBuffer{nullptr};
	std::array<cl_mem, 2> mStateBuffers{};
	bool toggle{false};
};
