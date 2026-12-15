// ResourceDefinition.slang
// Define all resources attributes available

module ResourceDefinition;

// ---------------- SCOPE ---------------- //
/**
 * Description : Specifies the scope of a resource.
 *
 * Example:
 * [Scope(CONTEXT)]
 * ParameterBlock<FrameData> frameData;
 */
[__AttributeUsage(_AttributeTargets.Var)]
public struct ScopeAttribute
{
    /**
    * Defines when the resource will be used during the drawing of a scene
    * - CONTEXT (0): Doesn't matter the current scene drawned, this will always be bound (global textures, global samplers, SSBO positions, etc...)
    * - WORLD (1): The resource is bind on a global scale of the scene and thus is accessible by every shader that reference it (Camera, SSBO lights, skybox, etc...)
    * - GROUP (2): The resource is bind on a group of objects per pipeline, thus every shader of this group will access it (Common data of certain pipeline, etc...)
    * - OBJECT (3): The resource is bind on a single object, thus only the shader of this object will access it (Object specification, etc...)
    */
    public int scope;
};

// SCOPE
public static const int CONTEXT = 0;
public static const int WORLD = 1;
public static const int GROUP = 2;
public static const int OBJECT = 3;


// ---------------- BUFFER ---------------- //
// ConstantBuffer<Data> = UniformBuffer
// StructuredBuffer<Data> = StorageBuffer
// RWStructuredBuffer<Data> = RWStorageBuffer

/**
 * Description : Specifies the memory residency, transfer direction, and CPU mapping policy for a shader buffer resource.
 *
 * Example:
 * [BufferMemoryAccess(DYNAMIC, ON_UPDATE_MAP)]
 * StructuredBuffer<InstanceData> g_Instances;
 */
[__AttributeUsage(_AttributeTargets.Var)]
public struct BufferMemoryAccess
{
    /**
     * Defines where the buffer resides in memory and its intended data flow:
     * - GPUONLY (0): Device-local memory optimized for fast GPU read/write. Not directly accessible by the CPU.
     * - UPLAOD (1) : Host-visible memory optimized for CPU-to-GPU transfer, used to upload data to GPU resources.
     * - READBACK (2): GPU-to-CPU transfer memory used to read compute or render results back on the host.
     * - DYNAMIC (3): Host-visible memory optimized for frequent CPU writes and GPU reads (e.g., per-frame constants or instance data).
     */
    public int usage;

    /**
     * Defines the CPU virtual address mapping lifetime for the buffer:
     * - NEVER_MAP (0): The buffer is never mapped to CPU address space (standard for GPUONLY resources).
     * - ON_UPDATE_MAP (1): The buffer is temporarily mapped only during explicit data upload or readback operations, then unmapped.
     * - ALWAYS_MAP (2): The buffer remains persistently mapped in CPU memory for its entire lifetime to avoid map/unmap overhead.
     */
    public int access;
};

// USAGE :
public static const int GPUONLY = 0;
public static const int UPLOAD = 1;
public static const int READBACK = 2;
public static const int DYNAMIC = 3;

// ACCESS :
public static const int NEVER_MAP = 0;
public static const int ON_UPDATE_MAP = 1;
public static const int ALWAYS_MAP = 2;