// Sample metadata (in a real app, this would come from the Android app)
const metadata = {
    resolution: "640x480",
    fps: 30,
    algorithm: "Canny Edge Detection",
    timestamp: new Date().toISOString()
};
// Update the DOM with metadata
function displayMetadata(data) {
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
    const img = document.getElementById("processedImage");
    if (img) {
        img.onerror = () => {
            img.alt = "Sample image not found. Export a frame from the Android app and place it here as 'sample_edge_detection.jpg'";
            img.style.border = "2px dashed #ccc";
        };
    }
});
export { displayMetadata };
