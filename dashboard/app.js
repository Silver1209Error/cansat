const fields = {
  packet: /Recv\s*#([+-]?\d+)/,
  temp: /Temp:\s*([+-]?(?:\d+\.?\d*|\.\d+))/,
  humidity: /Hum:\s*([+-]?(?:\d+\.?\d*|\.\d+))/,
  pressure: /Pressure:\s*([+-]?(?:\d+\.?\d*|\.\d+))/,
  altitude: /Altitude:\s*([+-]?(?:\d+\.?\d*|\.\d+))/,
  gas: /Gas:\s*([+-]?(?:\d+\.?\d*|\.\d+))/,
  accelX: /AccelX:\s*([+-]?(?:\d+\.?\d*|\.\d+))/,
  accelY: /AccelY:\s*([+-]?(?:\d+\.?\d*|\.\d+))/,
  accelZ: /AccelZ:\s*([+-]?(?:\d+\.?\d*|\.\d+))/,
  gyroX: /GyroX:\s*([+-]?(?:\d+\.?\d*|\.\d+))/,
  gyroY: /GyroY:\s*([+-]?(?:\d+\.?\d*|\.\d+))/,
  gyroZ: /GyroZ:\s*([+-]?(?:\d+\.?\d*|\.\d+))/
};

const history = {
  accelX: [], accelY: [], accelZ: [],
  gyroX: [], gyroY: [], gyroZ: []
};
const historyLimit = 60;

const status = document.querySelector("#status");
const connectButton = document.querySelector("#connect");
const disconnectButton = document.querySelector("#disconnect");
const output = document.querySelector("#output");

let port = null;
let reader = null;
let reading = false;

function setStatus(text, connected) {
  status.textContent = text;
  status.className = `status ${connected ? "connected" : "disconnected"}`;
}

function appendOutput(line) {
  output.textContent += `${line}\n`;
  output.scrollTop = output.scrollHeight;
  if (output.textContent.length > 20000) {
    output.textContent = output.textContent.slice(-10000);
  }
}

function formatNumber(value) {
  const number = Number(value);
  return Number.isFinite(number) ? number.toFixed(2) : "--";
}

function parseFrame(line) {
  appendOutput(line);
  for (const [name, pattern] of Object.entries(fields)) {
    const match = line.match(pattern);
    if (!match) continue;
    const value = match[1];
    const element = document.querySelector(`#${name}`);
    if (element) element.textContent = name === "packet" ? value : formatNumber(value);
  }

  for (const name of ["accelX", "accelY", "accelZ", "gyroX", "gyroY", "gyroZ"]) {
    const match = line.match(fields[name]);
    if (!match) continue;
    history[name].push(Number(match[1]));
    if (history[name].length > historyLimit) history[name].shift();
  }
  drawCharts();
}

async function connectSerial() {
  if (!("serial" in navigator)) {
    alert("Web Serial is not supported. Use a Chromium-based browser on HTTPS or localhost.");
    return;
  }

  try {
    port = await navigator.serial.requestPort();
    await port.open({ baudRate: 115200 });
    reader = port.readable.getReader();
    const decoder = new TextDecoder();
    let buffer = "";
    reading = true;
    connectButton.disabled = true;
    disconnectButton.disabled = false;
    setStatus("Connected", true);

    while (reading) {
      const { value, done } = await reader.read();
      if (done) break;
      buffer += decoder.decode(value, { stream: true });
      const lines = buffer.split(/\r?\n/);
      buffer = lines.pop() || "";
      lines.forEach(parseFrame);
    }
  } catch (error) {
    appendOutput(`[Dashboard] ${error.message}`);
  } finally {
    await disconnectSerial();
  }
}

async function disconnectSerial() {
  reading = false;
  if (reader) {
    try { await reader.cancel(); } catch (_) {}
    reader.releaseLock();
    reader = null;
  }
  if (port) {
    try { await port.close(); } catch (_) {}
    port = null;
  }
  connectButton.disabled = false;
  disconnectButton.disabled = true;
  setStatus("Disconnected", false);
}

function drawChart(canvasId, series, colors) {
  const canvas = document.querySelector(canvasId);
  const context = canvas.getContext("2d");
  const ratio = window.devicePixelRatio || 1;
  const width = canvas.clientWidth;
  const height = canvas.clientHeight || 220;
  canvas.width = width * ratio;
  canvas.height = height * ratio;
  context.scale(ratio, ratio);
  context.clearRect(0, 0, width, height);

  context.strokeStyle = "#263650";
  context.lineWidth = 1;
  for (let i = 0; i <= 4; i++) {
    const y = (height / 4) * i;
    context.beginPath();
    context.moveTo(0, y);
    context.lineTo(width, y);
    context.stroke();
  }

  const all = series.flat();
  let max = Math.max(10, ...all.map(Math.abs));
  if (!Number.isFinite(max)) max = 10;

  series.forEach((values, index) => {
    if (!values.length) return;
    context.strokeStyle = colors[index];
    context.lineWidth = 2;
    context.beginPath();
    values.forEach((value, position) => {
      const x = values.length === 1 ? width : (position / (historyLimit - 1)) * width;
      const y = height / 2 - (value / max) * (height * 0.42);
      if (position === 0) context.moveTo(x, y);
      else context.lineTo(x, y);
    });
    context.stroke();
  });
}

function drawCharts() {
  drawChart("#accelChart",
    [history.accelX, history.accelY, history.accelZ],
    ["#35c8dc", "#56d69a", "#ffb454"]);
  drawChart("#gyroChart",
    [history.gyroX, history.gyroY, history.gyroZ],
    ["#35c8dc", "#56d69a", "#ffb454"]);
}

connectButton.addEventListener("click", connectSerial);
disconnectButton.addEventListener("click", disconnectSerial);
document.querySelector("#clear").addEventListener("click", () => {
  output.textContent = "";
});
window.addEventListener("resize", drawCharts);
drawCharts();
