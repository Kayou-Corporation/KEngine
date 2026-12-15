// ShaderDefinition.slang
// Define all shader functions attributes available

module ShaderDefinition;

// ---------------- PASS ---------------- //
/**
 * Description : Specifies the type of pass a shader function will be used in.
 *
 * Example:
 * [Pass(COLOR_OPAQUE)]
 * void MyOpaquePass()
 * {
 *     // Pass implementation
 * }
 */
[__AttributeUsage(_AttributeTargets.Function)]
public struct PassAttribute
{
    /**
    *   Defines the type of pass the shader function will be used in:
    *   - NO_PASS (0): The shader function is not associated with any specific pass
    *   - COLOR_OPAQUE (1): The shader function will be used in an opaque color pass
    */
    public int passType;
};

public static const int NO_PASS = 0;
public static const int COLOR_OPAQUE = 1;