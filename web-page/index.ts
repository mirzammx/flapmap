// Frame metadata interface
interface FrameMetadata {
    resolution: string;
    fps: number;
    algorithm: string;
    timestamp: string;
}

// Sample metadata (in a real app, this would come from the Android app)
const metadata: FrameMetadata = {
    resolution: "1920x1080",
    fps: 28,
    algorithm: "Canny Edge Detection (OpenCV 4.5)",
    timestamp: new Date().toLocaleString()
};

// Update the DOM with metadata
function displayMetadata(data: FrameMetadata): void {
    const resolutionElement = document.getElementById("resolution");
    const fpsElement = document.getElementById("fps");
    const algorithmElement = document.getElementById("algorithm");
    const timestampElement = document.getElementById("timestamp");

    if (resolutionElement) {
        resolutionElement.textContent = `Resolution: ${data.resolution}`;
    }
    if (fpsElement) {
        fpsElement.textContent = `FPS: ${data.fps}`;
    }
    if (algorithmElement) {
        algorithmElement.textContent = `Algorithm: ${data.algorithm}`;
    }
    if (timestampElement) {
        timestampElement.textContent = `Timestamp: ${data.timestamp}`;
    }
}

// Initialize when DOM is loaded
document.addEventListener("DOMContentLoaded", () => {
    displayMetadata(metadata);
    
    // Handle image load error
    const img = document.getElementById("processedImage") as HTMLImageElement;
    if (img) {
        img.onerror = () => {
            img.alt = "Sample image not found. Export a frame from the Android app and place it here as 'sample_edge_detection.jpg'";
            img.style.border = "2px dashed #ccc";
        };
    }
});

export { FrameMetadata, displayMetadata };
