package com.assignment.edgedetection

import android.content.Context
import android.graphics.Bitmap
import android.opengl.GLES30
import android.opengl.GLSurfaceView
import android.opengl.GLUtils
import java.nio.ByteBuffer
import java.nio.ByteOrder
import java.nio.FloatBuffer
import javax.microedition.khronos.egl.EGLConfig
import javax.microedition.khronos.opengles.GL10

class EdgeDetectionGLSurfaceView(context: Context) : GLSurfaceView(context) {
    
    private val renderer: EdgeRenderer

    init {
        setEGLContextClientVersion(3)
        renderer = EdgeRenderer()
        setRenderer(renderer)
        renderMode = RENDERMODE_WHEN_DIRTY
    }

    class EdgeRenderer : Renderer {
        
        private var program = 0
        private var textureId = 0
        private var positionHandle = 0
        private var texCoordHandle = 0
        private var textureHandle = 0
        
        private var frameWidth = 640
        private var frameHeight = 480
        private var processedData: ByteBuffer? = null
        
        // Vertex coordinates for full-screen quad
        private val vertexCoords = floatArrayOf(
            -1.0f,  1.0f,  // top left
            -1.0f, -1.0f,  // bottom left
             1.0f, -1.0f,  // bottom right
             1.0f,  1.0f   // top right
        )
        
        // Texture coordinates
        private val textureCoords = floatArrayOf(
            0.0f, 0.0f,
            0.0f, 1.0f,
            1.0f, 1.0f,
            1.0f, 0.0f
        )
        
        private lateinit var vertexBuffer: FloatBuffer
        private lateinit var texCoordBuffer: FloatBuffer
        
        private val vertexShaderCode = """
            #version 300 es
            in vec4 vPosition;
            in vec2 vTexCoord;
            out vec2 TexCoord;
            
            void main() {
                gl_Position = vPosition;
                TexCoord = vTexCoord;
            }
        """.trimIndent()
        
        private val fragmentShaderCode = """
            #version 300 es
            precision mediump float;
            in vec2 TexCoord;
            out vec4 FragColor;
            uniform sampler2D uTexture;
            
            void main() {
                FragColor = texture(uTexture, TexCoord);
            }
        """.trimIndent()

        override fun onSurfaceCreated(gl: GL10?, config: EGLConfig?) {
            GLES30.glClearColor(0.0f, 0.0f, 0.0f, 1.0f)
            
            // Initialize buffers
            vertexBuffer = ByteBuffer.allocateDirect(vertexCoords.size * 4)
                .order(ByteOrder.nativeOrder())
                .asFloatBuffer()
                .apply {
                    put(vertexCoords)
                    position(0)
                }
            
            texCoordBuffer = ByteBuffer.allocateDirect(textureCoords.size * 4)
                .order(ByteOrder.nativeOrder())
                .asFloatBuffer()
                .apply {
                    put(textureCoords)
                    position(0)
                }
            
            // Create shader program
            val vertexShader = loadShader(GLES30.GL_VERTEX_SHADER, vertexShaderCode)
            val fragmentShader = loadShader(GLES30.GL_FRAGMENT_SHADER, fragmentShaderCode)
            
            program = GLES30.glCreateProgram().also {
                GLES30.glAttachShader(it, vertexShader)
                GLES30.glAttachShader(it, fragmentShader)
                GLES30.glLinkProgram(it)
            }
            
            positionHandle = GLES30.glGetAttribLocation(program, "vPosition")
            texCoordHandle = GLES30.glGetAttribLocation(program, "vTexCoord")
            textureHandle = GLES30.glGetUniformLocation(program, "uTexture")
            
            // Create texture
            val textures = IntArray(1)
            GLES30.glGenTextures(1, textures, 0)
            textureId = textures[0]
            
            GLES30.glBindTexture(GLES30.GL_TEXTURE_2D, textureId)
            GLES30.glTexParameteri(GLES30.GL_TEXTURE_2D, GLES30.GL_TEXTURE_MIN_FILTER, GLES30.GL_LINEAR)
            GLES30.glTexParameteri(GLES30.GL_TEXTURE_2D, GLES30.GL_TEXTURE_MAG_FILTER, GLES30.GL_LINEAR)
            GLES30.glTexParameteri(GLES30.GL_TEXTURE_2D, GLES30.GL_TEXTURE_WRAP_S, GLES30.GL_CLAMP_TO_EDGE)
            GLES30.glTexParameteri(GLES30.GL_TEXTURE_2D, GLES30.GL_TEXTURE_WRAP_T, GLES30.GL_CLAMP_TO_EDGE)
        }

        override fun onDrawFrame(gl: GL10?) {
            // Generate mock camera frame (grayscale gradient for demo)
            val mockFrame = generateMockFrame(frameWidth, frameHeight)
            
            // Process frame through JNI (OpenCV Canny)
            val edgesData = processFrameNative(mockFrame, frameWidth, frameHeight)
            
            // Update texture with processed data
            GLES30.glBindTexture(GLES30.GL_TEXTURE_2D, textureId)
            GLES30.glTexImage2D(
                GLES30.GL_TEXTURE_2D, 0, GLES30.GL_LUMINANCE,
                frameWidth, frameHeight, 0,
                GLES30.GL_LUMINANCE, GLES30.GL_UNSIGNED_BYTE,
                ByteBuffer.wrap(edgesData)
            )
            
            // Clear and draw
            GLES30.glClear(GLES30.GL_COLOR_BUFFER_BIT)
            GLES30.glUseProgram(program)
            
            // Set vertex positions
            GLES30.glEnableVertexAttribArray(positionHandle)
            GLES30.glVertexAttribPointer(positionHandle, 2, GLES30.GL_FLOAT, false, 0, vertexBuffer)
            
            // Set texture coordinates
            GLES30.glEnableVertexAttribArray(texCoordHandle)
            GLES30.glVertexAttribPointer(texCoordHandle, 2, GLES30.GL_FLOAT, false, 0, texCoordBuffer)
            
            // Bind texture
            GLES30.glActiveTexture(GLES30.GL_TEXTURE0)
            GLES30.glBindTexture(GLES30.GL_TEXTURE_2D, textureId)
            GLES30.glUniform1i(textureHandle, 0)
            
            // Draw quad
            GLES30.glDrawArrays(GLES30.GL_TRIANGLE_FAN, 0, 4)
            
            GLES30.glDisableVertexAttribArray(positionHandle)
            GLES30.glDisableVertexAttribArray(texCoordHandle)
        }

        override fun onSurfaceChanged(gl: GL10?, width: Int, height: Int) {
            GLES30.glViewport(0, 0, width, height)
        }
        
        private fun loadShader(type: Int, shaderCode: String): Int {
            return GLES30.glCreateShader(type).also { shader ->
                GLES30.glShaderSource(shader, shaderCode)
                GLES30.glCompileShader(shader)
            }
        }
        
        private fun generateMockFrame(width: Int, height: Int): ByteArray {
            // Generate a simple gradient pattern for testing
            val data = ByteArray(width * height)
            for (y in 0 until height) {
                for (x in 0 until width) {
                    data[y * width + x] = ((x + y) % 256).toByte()
                }
            }
            return data
        }
        
        // Native method declaration
        private external fun processFrameNative(
            inputData: ByteArray,
            width: Int,
            height: Int
        ): ByteArray
    }
}
