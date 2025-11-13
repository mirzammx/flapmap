// viewer.ts - TypeScript web viewer for edge detection frames

interface FrameStats {
    width: number;
    height: number;
    fps: number;
    mode: string;
    frameCount: number;
}

class FrameViewer {
    private canvas: HTMLCanvasElement;
    private ctx: CanvasRenderingContext2D;
    private stats: FrameStats;
    private animationInterval: number | null = null;

    constructor(canvasId: string) {
        this.canvas = document.getElementById(canvasId) as HTMLCanvasElement;
        if (!this.canvas) {
            throw new Error(`Canvas with id ${canvasId} not found`);
        }

        const context = this.canvas.getContext('2d');
        if (!context) {
            throw new Error('Could not get 2D context from canvas');
        }
        this.ctx = context;

        this.stats = {
            width: 640,
            height: 480,
            fps: 15.0,
            mode: 'Edge Detection',
            frameCount: 0
        };

        this.initCanvas();
        this.setupEventListeners();
    }

    private initCanvas(): void {
        this.canvas.width = this.stats.width;
        this.canvas.height = this.stats.height;
        this.drawPlaceholder();
        this.updateStatsDisplay();
    }

    private setupEventListeners(): void {
        const imageUpload = document.getElementById('imageUpload') as HTMLInputElement;
        const btnSample = document.getElementById('btnSample') as HTMLButtonElement;
        const btnClear = document.getElementById('btnClear') as HTMLButtonElement;
        const btnAnimate = document.getElementById('btnAnimate') as HTMLButtonElement;

        imageUpload?.addEventListener('change', (e) => this.handleImageUpload(e));
        btnSample?.addEventListener('click', () => this.loadSampleFrame());
        btnClear?.addEventListener('click', () => this.clearCanvas());
        btnAnimate?.addEventListener('click', () => this.toggleAnimation());
    }

    private handleImageUpload(event: Event): void {
        const input = event.target as HTMLInputElement;
        const file = input.files?.[0];

        if (file) {
            const reader = new FileReader();
            reader.onload = (e) => {
                const base64 = e.target?.result as string;
                this.displayImage(base64);
            };
            reader.readAsDataURL(file);
        }
    }

    public displayImage(base64Data: string): void {
        const img = new Image();
        img.onload = () => {
            this.canvas.width = img.width;
            this.canvas.height = img.height;
            this.ctx.clearRect(0, 0, this.canvas.width, this.canvas.height);
            this.ctx.drawImage(img, 0, 0);

            this.stats.width = img.width;
            this.stats.height = img.height;
            this.stats.frameCount++;
            this.updateStatsDisplay();
        };
        img.onerror = () => {
            console.error('Failed to load image');
            alert('Failed to load image. Please try a different file.');
        };
        img.src = base64Data;
    }

    private drawPlaceholder(): void {
        // Draw gradient background
        const gradient = this.ctx.createLinearGradient(0, 0, this.canvas.width, this.canvas.height);
        gradient.addColorStop(0, '#1e3c72');
        gradient.addColorStop(1, '#2a5298');
        this.ctx.fillStyle = gradient;
        this.ctx.fillRect(0, 0, this.canvas.width, this.canvas.height);

        // Draw text
        this.ctx.fillStyle = 'white';
        this.ctx.font = 'bold 24px Arial';
        this.ctx.textAlign = 'center';
        this.ctx.textBaseline = 'middle';
        this.ctx.fillText('No Frame Loaded', this.canvas.width / 2, this.canvas.height / 2 - 20);

        this.ctx.font = '16px Arial';
        this.ctx.fillText('Upload an image or load a sample', this.canvas.width / 2, this.canvas.height / 2 + 20);
    }

    private loadSampleFrame(): void {
        // Create a sample edge-detected frame using canvas
        this.canvas.width = 640;
        this.canvas.height = 480;

        // Draw gradient background
        const gradient = this.ctx.createRadialGradient(320, 240, 50, 320, 240, 300);
        gradient.addColorStop(0, '#ffffff');
        gradient.addColorStop(1, '#000000');
        this.ctx.fillStyle = gradient;
        this.ctx.fillRect(0, 0, 640, 480);

        // Draw some edge-like patterns (circles)
        this.ctx.strokeStyle = 'white';
        this.ctx.lineWidth = 2;

        for (let i = 0; i < 5; i++) {
            this.ctx.beginPath();
            this.ctx.arc(320, 240, 50 + i * 40, 0, Math.PI * 2);
            this.ctx.stroke();
        }

        // Draw grid pattern
        this.ctx.strokeStyle = 'rgba(255, 255, 255, 0.3)';
        this.ctx.lineWidth = 1;

        for (let x = 0; x < 640; x += 40) {
            this.ctx.beginPath();
            this.ctx.moveTo(x, 0);
            this.ctx.lineTo(x, 480);
            this.ctx.stroke();
        }

        for (let y = 0; y < 480; y += 40) {
            this.ctx.beginPath();
            this.ctx.moveTo(0, y);
            this.ctx.lineTo(640, y);
            this.ctx.stroke();
        }

        // Add text overlay
        this.ctx.fillStyle = 'rgba(0, 255, 136, 0.8)';
        this.ctx.font = 'bold 32px Arial';
        this.ctx.textAlign = 'center';
        this.ctx.fillText('SAMPLE EDGE DETECTION', 320, 50);

        this.stats.mode = 'Sample';
        this.stats.frameCount++;
        this.updateStatsDisplay();
    }

    private clearCanvas(): void {
        this.ctx.clearRect(0, 0, this.canvas.width, this.canvas.height);
        this.drawPlaceholder();
        this.stats.frameCount = 0;
        this.updateStatsDisplay();
    }

    private toggleAnimation(): void {
        if (this.animationInterval) {
            clearInterval(this.animationInterval);
            this.animationInterval = null;
        } else {
            this.animationInterval = window.setInterval(() => {
                // Simulate changing FPS
                this.stats.fps = Math.random() * 10 + 10; // Random FPS 10-20
                this.stats.frameCount++;
                this.updateStatsDisplay();
            }, 100);
        }
    }

    private updateStatsDisplay(): void {
        const resolutionEl = document.getElementById('resolution');
        const fpsEl = document.getElementById('fps');
        const modeEl = document.getElementById('mode');
        const frameCountEl = document.getElementById('frameCount');

        if (resolutionEl) resolutionEl.textContent = `${this.stats.width}x${this.stats.height}`;
        if (fpsEl) fpsEl.textContent = this.stats.fps.toFixed(1);
        if (modeEl) modeEl.textContent = this.stats.mode;
        if (frameCountEl) frameCountEl.textContent = this.stats.frameCount.toString();
    }

    public updateStats(newStats: Partial<FrameStats>): void {
        this.stats = { ...this.stats, ...newStats };
        this.updateStatsDisplay();
    }

    public exportFrameBase64(): string {
        return this.canvas.toDataURL('image/png');
    }
}

// Initialize viewer when DOM is loaded
document.addEventListener('DOMContentLoaded', () => {
    try {
        const viewer = new FrameViewer('frameCanvas');
        console.log('Frame viewer initialized successfully');
        console.log('OpenCV Edge Detection Web Viewer v1.0');

        // Make viewer globally accessible for debugging
        (window as any).frameViewer = viewer;

        // Log instructions
        console.log('Usage:');
        console.log('  1. Click "Upload Image" to load a processed frame');
        console.log('  2. Click "Load Sample Frame" to generate a test pattern');
        console.log('  3. Click "Animate Stats" to simulate live FPS updates');
    } catch (error) {
        console.error('Failed to initialize frame viewer:', error);
    }
});

// Export for module usage
export { FrameViewer, FrameStats };