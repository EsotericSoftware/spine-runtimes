// Spine UI Toolkit shader with Multiply blend mode. Same as Spine-UITK-Normal.shadergraph except for the
// Blend state of the Default pass. Shader Graph generated UITK code only compiles with the Unity version
// that generated it, so there is one SubShader per URP version range (newest first), selected via
// PackageRequirements. The pass code is shared with the other blend mode shaders, see Include/.
Shader "Spine/UITK/Multiply"
{
    Properties
    {
        [ToggleUI]_StraightAlphaTexture("Straight Alpha Texture", Float) = 1
        [HideInInspector][NoScaleOffset]unity_Lightmaps("unity_Lightmaps", 2DArray) = "" {}
        [HideInInspector][NoScaleOffset]unity_LightmapsInd("unity_LightmapsInd", 2DArray) = "" {}
        [HideInInspector][NoScaleOffset]unity_ShadowMasks("unity_ShadowMasks", 2DArray) = "" {}
    }

    // Unity 6000.7 and newer (URP 17.7+).
    SubShader
    {
        PackageRequirements
        {
            "com.unity.render-pipelines.universal": "17.7"
        }
        Tags
        {
            "RenderPipeline"="UniversalPipeline"
            "RenderType"="Transparent"
            "isCustomUITKShader"="true"
            "Queue"="Transparent"
            "ShaderGraphShader"="true"
            "ShaderGraphTargetId"=""
            "IgnoreProjector"="True"
            "PreviewType"="Plane"
            "CanUseSpriteAtlas"="True"
        }

        Pass
        {
            Name "Default"
            Cull Off
            Blend DstColor OneMinusSrcAlpha
            ZWrite Off

            HLSLPROGRAM
            #define SPINE_UITK_URP_17_7
            #pragma multi_compile_local _ _UIE_FORCE_GAMMA
            #include_with_pragmas "Include/Spine-UITK-URP17.6.hlsl"
            ENDHLSL
        }

        Pass
        {
            Name "SceneSelectionPass"
            Tags { "LightMode" = "SceneSelectionPass" }
            Cull Off
            Blend SrcAlpha OneMinusSrcAlpha
            ZWrite Off

            HLSLPROGRAM
            #define SPINE_UITK_URP_17_7
            #define SCENESELECTIONPASS 1
            #include_with_pragmas "Include/Spine-UITK-URP17.6.hlsl"
            ENDHLSL
        }

        Pass
        {
            Name "ScenePickingPass"
            Tags { "LightMode" = "Picking" }
            Cull Off
            Blend One Zero
            ZWrite On

            HLSLPROGRAM
            #define SPINE_UITK_URP_17_7
            #define SCENEPICKINGPASS 1
            #include_with_pragmas "Include/Spine-UITK-URP17.6.hlsl"
            ENDHLSL
        }
    }

    // Unity 6000.6 (URP 17.6).
    SubShader
    {
        PackageRequirements
        {
            "com.unity.render-pipelines.universal": "[17.6,17.7)"
        }
        Tags
        {
            "RenderPipeline"="UniversalPipeline"
            "RenderType"="Transparent"
            "isCustomUITKShader"="true"
            "Queue"="Transparent"
            "ShaderGraphShader"="true"
            "ShaderGraphTargetId"=""
            "IgnoreProjector"="True"
            "PreviewType"="Plane"
            "CanUseSpriteAtlas"="True"
        }

        Pass
        {
            Name "Default"
            Cull Off
            Blend DstColor OneMinusSrcAlpha
            ZWrite Off

            HLSLPROGRAM
            #pragma multi_compile_local _ _UIE_FORCE_GAMMA
            #include_with_pragmas "Include/Spine-UITK-URP17.6.hlsl"
            ENDHLSL
        }

        Pass
        {
            Name "SceneSelectionPass"
            Tags { "LightMode" = "SceneSelectionPass" }
            Cull Off
            Blend SrcAlpha OneMinusSrcAlpha
            ZWrite Off

            HLSLPROGRAM
            #define SCENESELECTIONPASS 1
            #include_with_pragmas "Include/Spine-UITK-URP17.6.hlsl"
            ENDHLSL
        }

        Pass
        {
            Name "ScenePickingPass"
            Tags { "LightMode" = "Picking" }
            Cull Off
            Blend One Zero
            ZWrite On

            HLSLPROGRAM
            #define SCENEPICKINGPASS 1
            #include_with_pragmas "Include/Spine-UITK-URP17.6.hlsl"
            ENDHLSL
        }
    }

    // Unity 6000.3 - 6000.5 (URP < 17.6).
    SubShader
    {
        PackageRequirements
        {
            "com.unity.render-pipelines.universal": "[17.0,17.6)"
        }
        Tags
        {
            "RenderPipeline"="UniversalPipeline"
            "RenderType"="Transparent"
            "Queue"="Transparent"
            "ShaderGraphShader"="true"
            "ShaderGraphTargetId"=""
            "IgnoreProjector"="True"
            "PreviewType"="Plane"
            "CanUseSpriteAtlas"="True"
            "isCustomUITKShader"="true"
        }

        Pass
        {
            Name "Default"
            Cull Off
            Blend DstColor OneMinusSrcAlpha
            ZWrite Off

            HLSLPROGRAM
            #pragma multi_compile_local _ _UIE_FORCE_GAMMA
            #include_with_pragmas "Include/Spine-UITK-URP17.3.hlsl"
            ENDHLSL
        }
    }
    CustomEditor "UnityEditor.ShaderGraph.GenericShaderGraphMaterialGUI"
    FallBack off
}
