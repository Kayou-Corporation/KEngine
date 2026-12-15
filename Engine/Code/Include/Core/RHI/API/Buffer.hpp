#pragma once

#include "RHI/API/RHI.hpp"
#include <vector>
BEGIN_NAMESPACE_CORE

class Device;

struct BufferSpecs
{
	uint32_t size;
	BufferUsage primaryUsage;
	std::vector<BufferUsage> additionalUsages;
	MemoryAccess memoryAccess;
	PipelineStage pipelineStage;
	std::vector<PipelineStage> additionalStages;
	// isPersistentMapped is not relevant for GpuOnly buffer !
	bool isPersistentMapped = true;
};

class Buffer
{
public:
	virtual ~Buffer() = default;

	// Warning : will return null if the buffer is GPU only
	KAPI virtual void* GetMappedData() const = 0;

	virtual bool GetIsGpuOnly() const { return m_isGpuOnly; }
	virtual MemoryAccess GetMemoryAccess() const { return m_access; }

	virtual uint32_t GetSize() const { return m_size; }

	virtual bool GetIsPersistentMapped() const { return m_isPersistentMapped; }

	virtual bool GetIsReadOnly() const { return m_isReadOnly; }

	//virtual void FlushMemory(uint32_t offset, uint32_t size) = 0;

protected:
	uint32_t m_size;
	MemoryAccess m_access;
	bool m_isGpuOnly = false;
	bool m_isPersistentMapped = false;
	bool m_isReadOnly = false;
};

END_NAMESPACE_CORE