#include "RHI/Vulkan/VulkanCommandList.hpp"

#include "RHI/Vulkan/VulkanBuffer.hpp"
#include "RHI/Vulkan/VulkanComputePipeline.hpp"
#include "RHI/Vulkan/VulkanDescriptorSet.hpp"
#include "RHI/Vulkan/VulkanDevice.hpp"
#include "RHI/Vulkan/VulkanImage.hpp"
#include "RHI/Vulkan/VulkanRenderpass.hpp"
#include "RHI/Vulkan/VulkanGraphicsPipeline.hpp"
#include"RHI/Vulkan/VulkanPipelineCommon.hpp"
#include "RHI/Vulkan/VulkanPushConstant.hpp"

BEGIN_NAMESPACE_CORE
	//----------- Open / Close --------------//
void VulkanCommandList::Open()
{
	if (m_isOpen)
	{
		return;
	}

	vk::CommandBufferBeginInfo beginInfo{};
	beginInfo.flags = vk::CommandBufferUsageFlagBits::eOneTimeSubmit;

	VK_CHECK_VOID(m_handle->cmdBuffer.begin(beginInfo), "Can't begin command buffer");

	m_isOpen = true;
}

void VulkanCommandList::Close()
{
	VK_CHECK_VOID(m_handle->cmdBuffer.end(),"Can't end command buffer");

	m_isOpen = false;
}

//----------- Dynamic Rendering --------------//
void VulkanCommandList::BeginRendering(const RenderingInfo& RHIRenderingInfo)
{
	vk::RenderingInfo info{};
	info.renderArea.offset = TranslateToVulkan(RHIRenderingInfo.offset);
	info.renderArea.extent = TranslateToVulkan(RHIRenderingInfo.extent);
	info.layerCount = RHIRenderingInfo.layerCount;
	info.colorAttachmentCount = RHIRenderingInfo.colorAttachmentCount;

	std::vector<vk::RenderingAttachmentInfo> colorAttachments;
	for (uint32_t i = 0; i < RHIRenderingInfo.colorAttachments.size(); ++i)
	{
		vk::RenderingAttachmentInfo colorAttachment = VulkanRenderpass::GetRenderingAttachmentInfo(RHIRenderingInfo.colorAttachments[i]);
		colorAttachments.push_back(colorAttachment);
	}
	info.pColorAttachments = colorAttachments.data();

	vk::RenderingAttachmentInfo depthAttachment = VulkanRenderpass::GetRenderingAttachmentInfo(RHIRenderingInfo.depthAttachment);
	info.pDepthAttachment = &depthAttachment;

	m_handle->cmdBuffer.beginRendering(info);
}

void VulkanCommandList::EndRendering()
{
	m_handle->cmdBuffer.endRendering();
}

//----------- Bind --------------//
void VulkanCommandList::BindDescriptorSet(PipelineLayoutHandle RHIPipelineLayout, std::string layoutName, DescriptorSetHandle RHIDescriptorSet, PipelineBindPoint RHIBindPoint)
{
	Core::KSharedPtr<VulkanPipelineLayout> RHVulkanIPipelineLayout = StaticCast<VulkanPipelineLayout>(RHIPipelineLayout);
	Core::KSharedPtr<VulkanDescriptorSet> RHIVulkanDescriptorSet = StaticCast<VulkanDescriptorSet>(RHIDescriptorSet);

	vk::PipelineLayout pipelineLayout = RHVulkanIPipelineLayout->GetHandle();
	vk::DescriptorSet descriptorSet = RHIVulkanDescriptorSet->GetHandle();
	vk::PipelineBindPoint bindPoint = TranslateToVulkan(RHIBindPoint);
	uint32_t layoutIndex = RHVulkanIPipelineLayout->GetDescriptorSetLayoutIndex(layoutName);

	m_handle->cmdBuffer.bindDescriptorSets(bindPoint, pipelineLayout, layoutIndex, 1,&descriptorSet, 0, nullptr);
}

void VulkanCommandList::BindDescriptorSet(PipelineLayoutHandle RHIPipelineLayout, uint32_t layoutIndex, DescriptorSetHandle RHIDescriptorSet, PipelineBindPoint RHIBindPoint)
{
	Core::KSharedPtr<VulkanPipelineLayout> RHVulkanIPipelineLayout = StaticCast<VulkanPipelineLayout>(RHIPipelineLayout);
	Core::KSharedPtr<VulkanDescriptorSet> RHIVulkanDescriptorSet = StaticCast<VulkanDescriptorSet>(RHIDescriptorSet);

	vk::PipelineLayout pipelineLayout = RHVulkanIPipelineLayout->GetHandle();
	vk::DescriptorSet descriptorSet = RHIVulkanDescriptorSet->GetHandle();
	vk::PipelineBindPoint bindPoint = TranslateToVulkan(RHIBindPoint);

	m_handle->cmdBuffer.bindDescriptorSets(bindPoint, pipelineLayout, layoutIndex, 1, &descriptorSet, 0, nullptr);
}

void VulkanCommandList::BindPushConstant(PipelineLayoutHandle pipelineLayout, PushConstantHandle pushConstant, uint32_t offset)
{
	Core::KSharedPtr<VulkanPipelineLayout> RHVulkanPipelineLayout = StaticCast<VulkanPipelineLayout>(pipelineLayout);
	Core::KSharedPtr<VulkanPushConstant> RHVulkanPushConstant = StaticCast<VulkanPushConstant>(pushConstant);

	vk::PipelineLayout vkPipelineLayout = RHVulkanPipelineLayout->GetHandle();
	vk::PushConstantRange vkPushConstantRange = RHVulkanPushConstant->GetVkRange();

	m_handle->cmdBuffer.pushConstants(vkPipelineLayout, vkPushConstantRange.stageFlags, offset, vkPushConstantRange.size, RHVulkanPushConstant->GetRawData());
}

void VulkanCommandList::BindVertexBuffer(BufferHandle RHIVertexBuffer, uint32_t offset)
{
	Core::KSharedPtr<VulkanBuffer> RHVulkanVertexBuffer = StaticCast<VulkanBuffer>(RHIVertexBuffer);

	vk::Buffer buffer = RHVulkanVertexBuffer->GetHandle();
	vk::DeviceSize vkOffset = static_cast<vk::DeviceSize>(offset);

	m_handle->cmdBuffer.bindVertexBuffers(0, { buffer }, { vkOffset });
}

void VulkanCommandList::BindIndexBuffer(BufferHandle RHIIndexBuffer, uint32_t offset)
{
	Core::KSharedPtr<VulkanBuffer> RHVulkanIndexBuffer = StaticCast<VulkanBuffer>(RHIIndexBuffer);

	vk::Buffer buffer = RHVulkanIndexBuffer->GetHandle();
	vk::DeviceSize vkOffset = static_cast<vk::DeviceSize>(offset);

	m_handle->cmdBuffer.bindIndexBuffer(buffer, vkOffset, vk::IndexType::eUint32);
}

//----------- Draw --------------//
void VulkanCommandList::SetViewport(const float x, const float y, const float width, const float height)
{
	vk::Viewport viewport{};
	viewport.x = x;
	viewport.y = y;
	viewport.width = width;
	viewport.height = height;
	viewport.minDepth = 0.0f;
	viewport.maxDepth = 1.0f;

	m_handle->cmdBuffer.setViewport(0, 1, &viewport);
}

void VulkanCommandList::SetScissor(uint32_t x, uint32_t y, uint32_t width, uint32_t height)
{
	vk::Rect2D scissor{};
	scissor.offset = vk::Offset2D{ static_cast<int32_t>(x), static_cast<int32_t>(y) };
	scissor.extent = vk::Extent2D{ width, height };

	m_handle->cmdBuffer.setScissor(0, 1, &scissor);
}

void VulkanCommandList::DrawIndexed(uint32_t indexCount, uint32_t instanceCount, uint32_t firstIndex, uint32_t vertexOffset, uint32_t firstInstance)
{
	m_handle->cmdBuffer.drawIndexed(indexCount, instanceCount, firstIndex, vertexOffset, firstInstance);
}

void VulkanCommandList::DrawIndirect(BufferHandle RHIBuffer, size_t offset, uint32_t drawCount, uint32_t stride)
{
	vk::Buffer bufferHandle = StaticCast<VulkanBuffer>(RHIBuffer)->GetHandle();
	m_handle->cmdBuffer.drawIndirect(bufferHandle, offset, drawCount, stride);
}

void VulkanCommandList::DrawIndexedIndirect(BufferHandle RHIBuffer, size_t offset, uint32_t drawCount, uint32_t stride)
{
	vk::Buffer bufferHandle = StaticCast<VulkanBuffer>(RHIBuffer)->GetHandle();
	m_handle->cmdBuffer.drawIndexedIndirect(bufferHandle, offset, drawCount, stride);
}

//----------- Compute --------------//
void VulkanCommandList::Dispatch(uint32_t groupCountX, uint32_t groupCountY, uint32_t groupCountZ)
{
	m_handle->cmdBuffer.dispatch(groupCountX, groupCountY, groupCountZ);
}

//----------- Set Buffer / Image Data --------------//
void VulkanCommandList::SetBufferData(BufferHandle RHIBuffer, void* data, uint32_t size, uint32_t offset)
{
	ASSERT((size + offset) <= RHIBuffer->GetSize(), "Data is too large");

	Core::KSharedPtr<VulkanBuffer> RHIVulkanBuffer = StaticCast<VulkanBuffer>(RHIBuffer);

	VmaAllocator memoryAllocator = m_handle->memoryAllocator;

	VmaAllocation bufferAllocation = RHIVulkanBuffer->GetAllocation();
	vk::PipelineStageFlags pipelineStage = RHIVulkanBuffer->GetPipelineStage();
	vk::Buffer bufferHandle = RHIVulkanBuffer->GetHandle();
	vk::AccessFlags bufferAccessFlags = GetAccessFlagsFromUsage(RHIVulkanBuffer->GetPrimaryUsage(), RHIVulkanBuffer->GetIsReadOnly());

	vk::CommandBuffer cmdBuffer = m_handle->cmdBuffer;

	VkMemoryPropertyFlags memPropFlags;
	vmaGetAllocationMemoryProperties(memoryAllocator, bufferAllocation, &memPropFlags);

	if (memPropFlags & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT)
	{
		VK_CHECK_VOID(static_cast<vk::Result>(vmaCopyMemoryToAllocation(memoryAllocator, data, bufferAllocation, offset, size)), "Failed to copy memory to buffer");

		// TODO : Check, not sure which size to use ? 
		vk::BufferMemoryBarrier bufferMemBarrier = GetBufferMemoryBarrier(RHIVulkanBuffer, offset, size, vk::AccessFlagBits::eHostWrite, bufferAccessFlags);

		cmdBuffer.pipelineBarrier(vk::PipelineStageFlagBits::eHost, pipelineStage, {}, nullptr, bufferMemBarrier, nullptr);
	}
	else
	{
#pragma region C-Style VMA
		VkBufferCreateInfo stagingCreateInfo{};
		stagingCreateInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
		stagingCreateInfo.size = size;
		stagingCreateInfo.usage = VK_BUFFER_USAGE_TRANSFER_SRC_BIT;

		VmaAllocationCreateInfo stagingAllocCreateInfo{};
		stagingAllocCreateInfo.usage = VMA_MEMORY_USAGE_AUTO;
		stagingAllocCreateInfo.flags = VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT | VMA_ALLOCATION_CREATE_MAPPED_BIT;

		VkBuffer stagingBuf;
		VmaAllocation stagingAlloc;
		VmaAllocationInfo stagingAllocInfo;
		VK_CHECK_VOID(static_cast<vk::Result>(vmaCreateBuffer(memoryAllocator, &stagingCreateInfo, &stagingAllocCreateInfo, &stagingBuf, &stagingAlloc, &stagingAllocInfo)), "Failed to create staging buffer");

		VK_CHECK_VOID(static_cast<vk::Result>(vmaCopyMemoryToAllocation(memoryAllocator, data, stagingAlloc, 0, size)), "Failed to copy memory to staging buffer");
#pragma endregion

		vk::BufferMemoryBarrier bufferMemBarrier = GetRawBufferMemoryBarrier(stagingBuf, 0, size, vk::AccessFlagBits::eHostWrite, vk::AccessFlagBits::eTransferRead);

		cmdBuffer.pipelineBarrier(vk::PipelineStageFlagBits::eHost, vk::PipelineStageFlagBits::eTransfer, {}, nullptr, bufferMemBarrier, nullptr);

		vk::BufferCopy bufferCopy{};
		bufferCopy.srcOffset = 0;
		bufferCopy.dstOffset = offset;
		bufferCopy.size = size;

		cmdBuffer.copyBuffer(stagingBuf, bufferHandle, bufferCopy);

		vk::BufferMemoryBarrier bufferMemBarrier2 = GetRawBufferMemoryBarrier(bufferHandle, offset, size, vk::AccessFlagBits::eTransferWrite, bufferAccessFlags);

		cmdBuffer.pipelineBarrier(vk::PipelineStageFlagBits::eTransfer, pipelineStage, {}, nullptr, bufferMemBarrier2, nullptr);

		TrackedStagingBufferPtr trackedStagingBuffer = Core::MakeShared<TrackedStagingBuffer>();
		trackedStagingBuffer->handle = stagingBuf;
		trackedStagingBuffer->allocation = stagingAlloc;
		trackedStagingBuffer->allocationInfo = stagingAllocInfo;

		m_handle->trackedStagingBuffers.push_back(trackedStagingBuffer);
	}
}

void VulkanCommandList::CopyBufferToBuffer(BufferHandle RHISrcBuffer, uint32_t srcOffset, BufferHandle RHIDstBuffer, uint32_t dstOffset, uint32_t size, bool returnSrcBufferToInitialStage, bool returnDstBufferToInitialStage)
{
	Core::KSharedPtr<VulkanBuffer> RHIVulkanSrcBuffer = StaticCast<VulkanBuffer>(RHISrcBuffer);
	Core::KSharedPtr<VulkanBuffer> RHIVulkanDstBuffer = StaticCast<VulkanBuffer>(RHIDstBuffer);

	vk::Buffer srcBuffer = RHIVulkanSrcBuffer->GetHandle();
	vk::Buffer dstBuffer = RHIVulkanDstBuffer->GetHandle();

	ASSERT((srcOffset + size) <= RHIVulkanSrcBuffer->GetSize(), "Src data is to large with the offset");
	ASSERT((dstOffset + size) <= RHIVulkanDstBuffer->GetSize(), "Dst data is to large with the offset");

	vk::CommandBuffer cmdBuffer = m_handle->cmdBuffer;

	// -------------------- WE NEED TO PREPARE SRC BUFFER SO DST BUFFER CAN READ IT ----------------------- //
	vk::BufferMemoryBarrier srcBufferPreparationBarrier = GetRawBufferMemoryBarrier(srcBuffer, srcOffset, size, RHIVulkanSrcBuffer->GetAccessMask(), vk::AccessFlagBits::eTransferRead);

	vk::PipelineStageFlags srcStageMask = srcBufferPreparationBarrier.srcAccessMask == vk::AccessFlagBits::eHostWrite ? vk::PipelineStageFlagBits::eHost : RHIVulkanSrcBuffer->GetPipelineStage();
	cmdBuffer.pipelineBarrier(srcStageMask, vk::PipelineStageFlagBits::eTransfer, {}, nullptr, srcBufferPreparationBarrier, nullptr);

	// -------------------- WE NEED TO PREPARE DST BUFFER IT CAN READ SRC BUFFER ----------------------- //
	vk::BufferMemoryBarrier dstBufferPreparationBarrier = GetRawBufferMemoryBarrier(dstBuffer, dstOffset, size, RHIVulkanDstBuffer->GetAccessMask(), vk::AccessFlagBits::eTransferWrite);

	vk::PipelineStageFlags dstBufferSrcStageMask = dstBufferPreparationBarrier.srcAccessMask == vk::AccessFlagBits::eHostWrite ? vk::PipelineStageFlagBits::eHost : RHIVulkanDstBuffer->GetPipelineStage();
	cmdBuffer.pipelineBarrier(dstBufferSrcStageMask, vk::PipelineStageFlagBits::eTransfer, {}, nullptr, dstBufferPreparationBarrier, nullptr);

	// -------------------- ACTUAL COPY ----------------------- //
	vk::BufferCopy bufferCopy{};
	bufferCopy.srcOffset = srcOffset;
	bufferCopy.dstOffset = dstOffset;
	bufferCopy.size = vk::DeviceSize(size);

	cmdBuffer.copyBuffer(srcBuffer, dstBuffer, bufferCopy);

	// -------------------- REVERT SRC BUFFER TO INITIAL ACCESS MASK ----------------------- //
	// TODO : probable issue with current srcAccessMask if returnSrcBufferToInitialStage = false, because not updtated ?
	if (returnSrcBufferToInitialStage)
	{
		vk::BufferMemoryBarrier srcBufferPostCopyBarrier = GetRawBufferMemoryBarrier(srcBuffer, srcOffset, size, vk::AccessFlagBits::eTransferRead, RHIVulkanSrcBuffer->GetAccessMask());

		vk::PipelineStageFlags srcPostCopySrcStageMask = vk::PipelineStageFlagBits::eTransfer;
		vk::PipelineStageFlags srcPostCopyDstStageMask = RHIVulkanSrcBuffer->GetPipelineStage();

		cmdBuffer.pipelineBarrier(srcPostCopySrcStageMask, srcPostCopyDstStageMask, {}, nullptr, srcBufferPostCopyBarrier, nullptr);
	}

	// -------------------- REVERT DST BUFFER TO INITIAL ACCESS MASK ----------------------- //
	if (returnDstBufferToInitialStage)
	{
		vk::BufferMemoryBarrier dstBufferPostCopyBarrier = GetRawBufferMemoryBarrier(dstBuffer, dstOffset, size, vk::AccessFlagBits::eTransferWrite, RHIVulkanDstBuffer->GetAccessMask());

		vk::PipelineStageFlags dstPostCopySrcStageMask = vk::PipelineStageFlagBits::eTransfer;
		vk::PipelineStageFlags dstPostCopyDstStageMask = RHIVulkanDstBuffer->GetPipelineStage();

		cmdBuffer.pipelineBarrier(dstPostCopySrcStageMask, dstPostCopyDstStageMask, {}, nullptr, dstBufferPostCopyBarrier, nullptr);
	}
}

void VulkanCommandList::SetImageData(ImageHandle RHIImage, void* data, uint32_t size)
{
	Core::KSharedPtr<VulkanImage> RHIVulkanImage = StaticCast<VulkanImage>(RHIImage);

	VmaAllocator allocator = m_handle->memoryAllocator;

	// -------------------- STAGING BUFFER ----------------------- // 
	VkBufferCreateInfo stagingCreateInfo{};
	stagingCreateInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
	stagingCreateInfo.size = size;
	stagingCreateInfo.usage = VK_BUFFER_USAGE_TRANSFER_SRC_BIT;

	VmaAllocationCreateInfo stagingAllocCreateInfo{};
	stagingAllocCreateInfo.usage = VMA_MEMORY_USAGE_AUTO;
	stagingAllocCreateInfo.flags = VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT | VMA_ALLOCATION_CREATE_MAPPED_BIT;

	VkBuffer stagingBuf;
	VmaAllocation stagingAlloc;
	VmaAllocationInfo stagingAllocInfo;
	VK_CHECK_VOID(static_cast<vk::Result>(vmaCreateBuffer(allocator, &stagingCreateInfo, &stagingAllocCreateInfo, &stagingBuf, &stagingAlloc, &stagingAllocInfo)), "Failed to create staging buffer");

	VK_CHECK_VOID(static_cast<vk::Result>(vmaCopyMemoryToAllocation(allocator, data, stagingAlloc, 0, size)), "Failed to copy memory to staging buffer");


	// --------------------  COPY DATA TO GPU IMAGE ----------------------- // 
	vk::CommandBuffer cmdBuffer = m_handle->cmdBuffer;

	vk::BufferMemoryBarrier bufferMemBarrier = GetRawBufferMemoryBarrier(stagingBuf, 0, size, vk::AccessFlagBits::eHostWrite, vk::AccessFlagBits::eTransferRead);

	cmdBuffer.pipelineBarrier(vk::PipelineStageFlagBits::eHost, vk::PipelineStageFlagBits::eTransfer, {}, nullptr, bufferMemBarrier, nullptr);

	uint32_t layers = RHIVulkanImage->GetLayersCount();
	uint32_t mips = RHIVulkanImage->GetMipLevels();
	uint32_t bytesPerPixel = RHIVulkanImage->GetBytesPerPixel();
	vk::Extent3D extent = RHIVulkanImage->GetVulkanExtent();
	vk::ImageAspectFlags aspect = RHIVulkanImage->GetAspect();

	vk::ImageMemoryBarrier transitionToCopyLayout = GetRawImageMemoryBarrier(RHIVulkanImage->GetHandle(), vk::ImageLayout::eUndefined, vk::ImageLayout::eTransferDstOptimal, aspect, mips, layers, vk::AccessFlagBits::eNone, vk::AccessFlagBits::eTransferWrite);

	cmdBuffer.pipelineBarrier(vk::PipelineStageFlagBits::eTopOfPipe, vk::PipelineStageFlagBits::eTransfer, {}, nullptr, nullptr, transitionToCopyLayout);

	std::vector<vk::BufferImageCopy> regions;
	vk::DeviceSize copyOffset = 0;
	
	for (uint32_t layer = 0; layer < layers; ++layer)
	{
		for (uint32_t mip = 0; mip < mips; ++mip)
		{
			vk::Extent3D mipExtent;
			mipExtent.width = std::max(1u, extent.width >> mip);
			mipExtent.height = std::max(1u, extent.height >> mip);
			mipExtent.depth = std::max(1u, extent.depth >> mip);

			vk::BufferImageCopy region;
			region.bufferOffset = copyOffset;
			region.bufferRowLength = 0;
			region.bufferImageHeight = 0;
			region.imageSubresource.aspectMask = aspect;
			region.imageSubresource.mipLevel = mip;
			region.imageSubresource.baseArrayLayer = layer;
			region.imageSubresource.layerCount = 1; 
			region.imageOffset = vk::Offset3D();
			region.imageExtent = mipExtent;

			regions.push_back(region);

			copyOffset += static_cast<vk::DeviceSize>(mipExtent.width) * mipExtent.height * mipExtent.depth * bytesPerPixel;
		}
	}

	cmdBuffer.copyBufferToImage(stagingBuf, RHIVulkanImage->GetHandle(), vk::ImageLayout::eTransferDstOptimal, regions);

	// --------------------  GETTING RID OF THE STAGING BUFFER ----------------------- // 

	// Getting rid of the staging buffer later in Queue::Submit
	TrackedStagingBufferPtr trackedStagingBuffer = Core::MakeShared<TrackedStagingBuffer>();
	trackedStagingBuffer->handle = stagingBuf;
	trackedStagingBuffer->allocation = stagingAlloc;
	trackedStagingBuffer->allocationInfo = stagingAllocInfo;
	m_handle->trackedStagingBuffers.push_back(trackedStagingBuffer);


	// --------------------  TRANSITION TO FINAL LAYOUT FOR USE ----------------------- // 
	vk::ImageLayout finalLayout = RHIVulkanImage->GetVulkanTargetLayout();

	// A little bit "hardcode" but this function should only be use with a final layout = transitionToFinalLayout
	vk::ImageMemoryBarrier transitionToFinalLayout = GetRawImageMemoryBarrier(RHIVulkanImage->GetHandle(), vk::ImageLayout::eTransferDstOptimal, finalLayout, aspect, mips, layers, vk::AccessFlagBits::eTransferWrite, vk::AccessFlagBits::eShaderRead);

	cmdBuffer.pipelineBarrier(vk::PipelineStageFlagBits::eTransfer, vk::PipelineStageFlagBits::eFragmentShader, {}, nullptr, nullptr, transitionToFinalLayout);
}

void VulkanCommandList::CopyImageToImage(ImageHandle RHISrcImage, Extent3D srcOffset, ImageHandle RHIDstImage, Extent3D dstOffset, bool returnSrcImageToInitialStage, bool returnDstImageToInitialStage)
{
	Core::KSharedPtr<VulkanImage> VulkanSrcImage = StaticCast<VulkanImage>(RHISrcImage);
	Core::KSharedPtr<VulkanImage> VulkanDstImage = StaticCast<VulkanImage>(RHIDstImage);

	vk::Image srcHangle = VulkanSrcImage->GetHandle();
	vk::Image dstHangle = VulkanDstImage->GetHandle();
	
	vk::ImageLayout srcImageLayout = VulkanSrcImage->GetVulkanCurrentLayout();
	vk::AccessFlags srcCurrentAccessMask = GetSrcAccessMask(srcImageLayout);
	
	vk::ImageLayout dstImageLayout = VulkanDstImage->GetVulkanCurrentLayout();
	vk::AccessFlags dstCurrentAccessMask = GetSrcAccessMask(dstImageLayout);

	vk::Offset3D vkSrcOffset = vk::Offset3D(srcOffset.x, srcOffset.y, srcOffset.z);
	vk::Offset3D vkDstOffset = vk::Offset3D(dstOffset.x, dstOffset.y, dstOffset.z);
	
	vk::CommandBuffer cmdBuffer = m_handle->cmdBuffer;
	
	//----------- Prepae Src image for transfer --------------//
	vk::ImageMemoryBarrier srcPreparationBarrier = GetImageMemoryBarrier(VulkanSrcImage, vk::ImageLayout::eTransferSrcOptimal, srcCurrentAccessMask, vk::AccessFlagBits::eTransferRead);

	//----------- Prepae Dst image for transfer --------------//
	vk::ImageMemoryBarrier dstPreparationBarrier = GetImageMemoryBarrier(VulkanDstImage, vk::ImageLayout::eTransferDstOptimal, dstCurrentAccessMask, vk::AccessFlagBits::eTransferWrite);

	//----------- Apply Preparation --------------//
	cmdBuffer.pipelineBarrier(vk::PipelineStageFlagBits::eTopOfPipe, vk::PipelineStageFlagBits::eTransfer, {}, nullptr, nullptr, { srcPreparationBarrier, dstPreparationBarrier });

	//----------- Actual Copy --------------//
	
	vk::ImageCopy copyRegion{};
	copyRegion.srcSubresource.aspectMask = VulkanSrcImage->GetAspect();
	copyRegion.srcSubresource.mipLevel = 0;
	copyRegion.srcSubresource.baseArrayLayer = 0;
	copyRegion.srcSubresource.layerCount = VulkanSrcImage->GetLayersCount();
	copyRegion.srcOffset = vkSrcOffset;
	copyRegion.dstSubresource.aspectMask = VulkanDstImage->GetAspect();
	copyRegion.srcSubresource.mipLevel = 0;
	copyRegion.srcSubresource.baseArrayLayer = 0;
	copyRegion.srcSubresource.layerCount = VulkanDstImage->GetLayersCount();
	copyRegion.srcOffset = vkDstOffset;

	cmdBuffer.copyImage(srcHangle, srcImageLayout, dstHangle, dstImageLayout, copyRegion);

	//----------- Prepare Src image to return to initial stage --------------//
	if (returnSrcImageToInitialStage)
	{
		vk::ImageMemoryBarrier srcRestoreBarrier = GetImageMemoryBarrier(VulkanSrcImage, VulkanSrcImage->GetVulkanTargetLayout(), vk::AccessFlagBits::eTransferRead, srcCurrentAccessMask);
		cmdBuffer.pipelineBarrier(vk::PipelineStageFlagBits::eTransfer, vk::PipelineStageFlagBits::eAllCommands, {}, nullptr, nullptr, srcRestoreBarrier);
	}

	//----------- Prepare Dst image to return to initial stage --------------//
	if (returnDstImageToInitialStage)
	{
		vk::ImageMemoryBarrier dstRestoreBarrier = GetImageMemoryBarrier(VulkanDstImage, VulkanDstImage->GetVulkanTargetLayout(), vk::AccessFlagBits::eTransferWrite, dstCurrentAccessMask);
		cmdBuffer.pipelineBarrier(vk::PipelineStageFlagBits::eTransfer, vk::PipelineStageFlagBits::eAllCommands, {}, nullptr, nullptr, dstRestoreBarrier);
	}
}

//----------- Transition Image Layout --------------//
void VulkanCommandList::TransitionImageLayout(ImageHandle RHIImage, Layout RHIDstLayout)
{
	Core::KSharedPtr<VulkanImage> RHIVulkanImage = StaticCast<VulkanImage>(RHIImage);

	vk::ImageLayout oldLayout = RHIVulkanImage->GetVulkanCurrentLayout();
	vk::ImageLayout newLayout = TranslateToVulkan(RHIDstLayout);

	vk::ImageMemoryBarrier barrier{};
	barrier.oldLayout = RHIVulkanImage->GetVulkanCurrentLayout();
	barrier.newLayout = newLayout;
	barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	barrier.image = RHIVulkanImage->GetHandle();

	if (newLayout == vk::ImageLayout::eDepthStencilAttachmentOptimal)
	{
			barrier.subresourceRange.aspectMask = vk::ImageAspectFlagBits::eDepth;
	}
	else 
	{
		barrier.subresourceRange.aspectMask = vk::ImageAspectFlagBits::eColor;
	}

	barrier.subresourceRange.baseMipLevel = 0;
	barrier.subresourceRange.levelCount = RHIVulkanImage->GetMipLevels();
	barrier.subresourceRange.baseArrayLayer = 0;
	barrier.subresourceRange.layerCount = RHIVulkanImage->GetLayersCount();

	vk::PipelineStageFlags srcStage;
	vk::PipelineStageFlags dstStage;

	if (oldLayout == vk::ImageLayout::eUndefined && newLayout == vk::ImageLayout::eColorAttachmentOptimal) 
	{
		barrier.srcAccessMask = vk::AccessFlags();
		barrier.dstAccessMask = vk::AccessFlagBits::eColorAttachmentWrite;
		srcStage = vk::PipelineStageFlagBits::eTopOfPipe;
		dstStage = vk::PipelineStageFlagBits::eColorAttachmentOutput;
	}
	else if (oldLayout == vk::ImageLayout::eUndefined && newLayout == vk::ImageLayout::eDepthStencilAttachmentOptimal) 
	{
		barrier.srcAccessMask = vk::AccessFlags();
		barrier.dstAccessMask = vk::AccessFlagBits::eDepthStencilAttachmentWrite;
		srcStage = vk::PipelineStageFlagBits::eTopOfPipe;
		dstStage = vk::PipelineStageFlagBits::eEarlyFragmentTests;
	}
	else if (oldLayout == vk::ImageLayout::eColorAttachmentOptimal && newLayout == vk::ImageLayout::ePresentSrcKHR)
	{
		barrier.srcAccessMask = vk::AccessFlagBits::eColorAttachmentWrite;
		barrier.dstAccessMask = vk::AccessFlags();
		srcStage = vk::PipelineStageFlagBits::eColorAttachmentOutput;
		dstStage = vk::PipelineStageFlagBits::eBottomOfPipe;
	}

	m_handle->cmdBuffer.pipelineBarrier(srcStage, dstStage, vk::DependencyFlags(), nullptr, nullptr, barrier);	
	
	RHIVulkanImage->SetCurrentLayout(newLayout);
}

//----------- Pipeline --------------//
void VulkanCommandList::BindPipeline(PipelineHandle RHIPipeline)
{
	PipelineType RHIType = RHIPipeline->GetType();
	vk::PipelineBindPoint bindPoint = TranslateToVulkan(RHIType);

	vk::Pipeline pipeline;
	if (RHIType == PipelineType::Graphics)
	{
		pipeline = StaticCast<VulkanGraphicsPipeline>(RHIPipeline)->GetHandle();

	}
	else if (RHIType == PipelineType::Compute)
	{
		pipeline = StaticCast<VulkanComputePipeline>(RHIPipeline)->GetHandle();
	}

	m_handle->cmdBuffer.bindPipeline(bindPoint, pipeline);
}


//------------------- PUBLIC VULKAN ------------------//
vk::BufferMemoryBarrier VulkanCommandList::GetBufferMemoryBarrier(Core::KSharedPtr<VulkanBuffer> RHIVulkanBuffer, uint32_t offset, uint32_t size, vk::AccessFlags srcAccessMask, vk::AccessFlags dstAccessMask)
{
	vk::BufferMemoryBarrier barrier{};
	barrier.srcAccessMask = srcAccessMask;
	barrier.dstAccessMask = dstAccessMask;
	barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	barrier.buffer = RHIVulkanBuffer->GetHandle();
	barrier.offset = offset;
	barrier.size = size;

	return barrier;
}

vk::BufferMemoryBarrier VulkanCommandList::GetRawBufferMemoryBarrier(vk::Buffer buffer, uint32_t offset, uint32_t size, vk::AccessFlags srcAccessMask, vk::AccessFlags dstAccessMask)
{
	vk::BufferMemoryBarrier barrier{};
	barrier.srcAccessMask = srcAccessMask;
	barrier.dstAccessMask = dstAccessMask;
	barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	barrier.buffer = buffer;
	barrier.offset = offset;
	barrier.size = size;

	return barrier;
}

vk::ImageMemoryBarrier VulkanCommandList::GetImageMemoryBarrier(Core::KSharedPtr<VulkanImage> RHIVulkanImage, vk::ImageLayout dstLayout, vk::AccessFlags srcAccessMask, vk::AccessFlags dstAccessMask)
{
	vk::ImageLayout currentLayout = RHIVulkanImage->GetVulkanCurrentLayout();

	vk::ImageMemoryBarrier barrier{};
	barrier.oldLayout = currentLayout;
	barrier.newLayout = dstLayout;
	barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	barrier.image = RHIVulkanImage->GetHandle();
	barrier.subresourceRange.aspectMask = RHIVulkanImage->GetAspect();
	barrier.subresourceRange.baseMipLevel = 0;
	barrier.subresourceRange.levelCount = RHIVulkanImage->GetMipLevels();
	barrier.subresourceRange.baseArrayLayer = 0;
	barrier.subresourceRange.layerCount = RHIVulkanImage->GetLayersCount();
	barrier.srcAccessMask = srcAccessMask;
	barrier.dstAccessMask = dstAccessMask;

	return barrier;
}

vk::ImageMemoryBarrier VulkanCommandList::GetRawImageMemoryBarrier(vk::Image image, vk::ImageLayout currentLayout, vk::ImageLayout dstLayout, vk::ImageAspectFlags aspect, uint32_t mipsLevel, uint32_t layersCount, vk::AccessFlags srcAccessMask, vk::AccessFlags dstAccessMask)
{
	vk::ImageMemoryBarrier barrier{};
	barrier.oldLayout = currentLayout;
	barrier.newLayout = dstLayout;
	barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	barrier.image = image;
	barrier.subresourceRange.aspectMask = aspect;
	barrier.subresourceRange.baseMipLevel = 0;
	barrier.subresourceRange.levelCount = mipsLevel;
	barrier.subresourceRange.baseArrayLayer = 0;
	barrier.subresourceRange.layerCount = layersCount;
	barrier.srcAccessMask = srcAccessMask;
	barrier.dstAccessMask = dstAccessMask;

	return barrier;
}

vk::AccessFlags VulkanCommandList::GetSrcAccessMask(vk::ImageLayout layout)
{
	switch (layout)
	{
	case vk::ImageLayout::eUndefined:
		return vk::AccessFlagBits::eNone;

	case vk::ImageLayout::eColorAttachmentOptimal:
		return vk::AccessFlagBits::eColorAttachmentWrite;

	case vk::ImageLayout::eDepthStencilAttachmentOptimal:
	case vk::ImageLayout::eDepthAttachmentOptimal:
	case vk::ImageLayout::eStencilAttachmentOptimal:
		return vk::AccessFlagBits::eDepthStencilAttachmentWrite;

	case vk::ImageLayout::eShaderReadOnlyOptimal:
		return vk::AccessFlagBits::eShaderRead;

	case vk::ImageLayout::eTransferSrcOptimal:
		return vk::AccessFlagBits::eTransferRead;

	case vk::ImageLayout::eTransferDstOptimal:
		return vk::AccessFlagBits::eTransferWrite;

	case vk::ImageLayout::ePresentSrcKHR:
		return vk::AccessFlagBits::eNone;

	case vk::ImageLayout::eGeneral:
		return vk::AccessFlagBits::eShaderRead | vk::AccessFlagBits::eShaderWrite;

	default:
		return vk::AccessFlagBits::eNone;
	}
}

END_NAMESPACE_CORE