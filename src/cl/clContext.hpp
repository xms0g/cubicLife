#pragma once
#include <string_view>
#include <array>
#include <OpenCL/opencl.h>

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
	cl_kernel createKernel(std::string_view path, std::string_view name) const;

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
