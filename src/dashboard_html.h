#ifndef DASHBOARD_HTML_H
#define DASHBOARD_HTML_H

const char DASHBOARD_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Vinyl Player | Control Center</title>
    <style>
        :root {
            --primary: #ff4d4d;
            --bg: #0a0a0b;
            --card: #161618;
            --text: #ffffff;
            --text-dim: #a0a0a0;
            --accent: #2d2d30;
        }

        * {
            margin: 0;
            padding: 0;
            box-sizing: border-box;
            font-family: 'Inter', -apple-system, sans-serif;
        }

        body {
            background: var(--bg);
            color: var(--text);
            display: flex;
            justify-content: center;
            align-items: center;
            min-height: 100vh;
            overflow: hidden;
        }

        .container {
            width: 100%;
            max-width: 440px;
            padding: 2rem;
            text-align: center;
            background: linear-gradient(145deg, var(--card), #0f0f10);
            border-radius: 40px;
            box-shadow: 0 25px 50px -12px rgba(0, 0, 0, 0.5);
            border: 1px solid rgba(255, 255, 255, 0.05);
            position: relative;
        }

        /* Vinyl Animation */
        .vinyl-container {
            position: relative;
            width: 260px;
            height: 260px;
            margin: 0 auto 2rem;
        }

        .vinyl {
            width: 100%;
            height: 100%;
            background: radial-gradient(circle at center, #111 0%, #000 100%);
            border-radius: 50%;
            border: 8px solid #1a1a1a;
            box-shadow: 0 0 30px rgba(0,0,0,0.8), inset 0 0 20px rgba(255,255,255,0.05);
            display: flex;
            justify-content: center;
            align-items: center;
            transition: transform 0.8s cubic-bezier(0.175, 0.885, 0.32, 1.275);
            animation: spin 3s linear infinite paused;
        }

        .vinyl.playing {
            animation-play-state: running;
        }

        .label {
            width: 90px;
            height: 90px;
            background: var(--primary);
            border-radius: 50%;
            display: flex;
            justify-content: center;
            align-items: center;
            color: white;
            font-weight: bold;
            font-size: 0.8rem;
            border: 4px solid #000;
        }

        @keyframes spin {
            from { transform: rotate(0deg); }
            to { transform: rotate(360deg); }
        }

        /* Info Section */
        h1 { font-size: 1.5rem; margin-bottom: 0.5rem; letter-spacing: -0.5px; }
        .tag-info { color: var(--text-dim); font-size: 0.9rem; margin-bottom: 2rem; }

        /* Controls */
        .controls {
            display: flex;
            justify-content: space-between;
            align-items: center;
            margin-bottom: 2rem;
        }

        .btn {
            background: var(--accent);
            border: none;
            color: white;
            width: 60px;
            height: 60px;
            border-radius: 50%;
            cursor: pointer;
            transition: all 0.2s ease;
            display: flex;
            justify-content: center;
            align-items: center;
        }

        .btn:active { transform: scale(0.9); }
        .btn.primary { background: var(--primary); width: 80px; height: 80px; }

        .btn svg { width: 24px; height: 24px; fill: currentColor; }

        /* Volume Slider */
        .volume-container {
            background: rgba(255, 255, 255, 0.05);
            padding: 1rem;
            border-radius: 20px;
            display: flex;
            align-items: center;
            gap: 15px;
        }

        input[type=range] {
            flex: 1;
            accent-color: var(--primary);
            cursor: pointer;
        }

        .status-dot {
            position: absolute;
            top: 30px;
            right: 30px;
            width: 10px;
            height: 10px;
            background: #444;
            border-radius: 50%;
        }
        .status-dot.online { background: #00ff88; box-shadow: 0 0 10px #00ff88; }

    </style>
</head>
<body>
    <div class="container">
        <div id="statusDot" class="status-dot"></div>
        <div class="vinyl-container">
            <div id="vinylDisk" class="vinyl">
                <div class="label">VINYL</div>
            </div>
        </div>

        <h1 id="playbackState">PAUSED</h1>
        <div id="tagUID" class="tag-info">No Record Detected</div>

        <div class="controls">
            <button class="btn" onclick="sendCommand('PREV')">
                <svg viewBox="0 0 24 24"><path d="M6 6h2v12H6zm3.5 6l8.5 6V6z"/></svg>
            </button>
            <button id="playBtn" class="btn primary" onclick="sendCommand('TOGGLE')">
                <svg id="playIcon" viewBox="0 0 24 24"><path d="M8 5v14l11-7z"/></svg>
            </button>
            <button class="btn" onclick="sendCommand('NEXT')">
                <svg viewBox="0 0 24 24"><path d="M6 18l8.5-6L6 6zm9-12h2v12h-2z"/></svg>
            </button>
        </div>

        <div class="volume-container">
            <svg style="width:20px; height:20px; fill:var(--text-dim)" viewBox="0 0 24 24"><path d="M3 9v6h4l5 5V4L7 9H3zm13.5 3c0-1.77-1.02-3.29-2.5-4.03v8.05c1.48-.73 2.5-2.25 2.5-4.02z"/></svg>
            <input type="range" id="volumeRange" min="0" max="100" value="50" onchange="updateVolume(this.value)">
            <span id="volLabel" style="width:30px; font-size:0.8rem">50%</span>
        </div>

        <div class="volume-container" style="margin-top: 15px;">
            <svg style="width:20px; height:20px; fill:var(--text-dim)" viewBox="0 0 24 24"><path d="M12 2C6.48 2 2 6.48 2 12s4.48 10 10 10 10-4.48 10-10S17.52 2 12 2zm5 11h-4v4h-2v-4H7v-2h4V7h2v4h4v2z"/></svg>
            <input type="range" id="speedRange" min="50" max="2500" step="10" value="100" onchange="updateSpeed(this.value)">
            <span id="speedLabel" style="width:45px; font-size:0.8rem">100</span>
        </div>
    </div>

    <script>
        let isPlaying = false;

        async function updateStatus() {
            try {
                const response = await fetch('/status');
                const data = await response.json();
                
                document.getElementById('statusDot').classList.add('online');
                document.getElementById('tagUID').innerText = data.tag || "No Record Detected";
                document.getElementById('playbackState').innerText = data.playing ? "PLAYING" : "PAUSED";
                document.getElementById('volLabel').innerText = data.volume + "%";
                document.getElementById('volumeRange').value = data.volume;
                document.getElementById('speedLabel').innerText = data.speed;
                document.getElementById('speedRange').value = data.speed;
                
                isPlaying = data.playing;
                const vinyl = document.getElementById('vinylDisk');
                const playIcon = document.getElementById('playIcon');

                if (isPlaying) {
                    vinyl.classList.add('playing');
                    playIcon.innerHTML = '<path d="M6 19h4V5H6v14zm8-14v14h4V5h-4z"/>';
                } else {
                    vinyl.classList.remove('playing');
                    playIcon.innerHTML = '<path d="M8 5v14l11-7z"/>';
                }
            } catch (e) {
                document.getElementById('statusDot').classList.remove('online');
            }
        }

        async function sendCommand(cmd) {
            await fetch('/api/control', {
                method: 'POST',
                headers: {'Content-Type': 'application/json'},
                body: JSON.stringify({type: cmd, value: ""})
            });
            updateStatus();
        }

        async function updateVolume(val) {
            document.getElementById('volLabel').innerText = val + "%";
            await fetch('/api/control', {
                method: 'POST',
                headers: {'Content-Type': 'application/json'},
                body: JSON.stringify({type: 'VOLUME', value: val.toString()})
            });
        }

        async function updateSpeed(val) {
            document.getElementById('speedLabel').innerText = val;
            await fetch('/api/control', {
                method: 'POST',
                headers: {'Content-Type': 'application/json'},
                body: JSON.stringify({type: 'SPEED', value: val.toString()})
            });
        }

        setInterval(updateStatus, 1500);
        updateStatus();
    </script>
</body>
</html>
)rawliteral";

#endif
