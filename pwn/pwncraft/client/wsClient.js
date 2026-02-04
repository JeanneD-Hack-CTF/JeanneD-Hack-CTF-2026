
const PROTOCOL_VERSION = 1;
const CONTROL_QUERY = 0x0;
const CONTROL_ANSWER = 0x1;

// Opcodes
const OPCODE_READ_MAP = 0x01;
const OPCODE_UPDATE_MAP = 0x02;
const OPCODE_EXIT = 0x03;
const OPCODE_MAP_DIMENSION = 0x04;
const OPCODE_ACK_UPDATE = 0x10;

// Encode a protocol frame to an ArrayBuffer for sending
function encodeFrame(frame) {
  const payloadLength = frame.payload ? frame.payload.byteLength : 0;
  const buffer = new ArrayBuffer(4 + payloadLength);
  const view = new DataView(buffer);
  const uint8 = new Uint8Array(buffer);

  uint8[0] = ((frame.version & 0x0F) << 4) | (frame.control & 0x0F);
  uint8[1] = frame.opcode;
  view.setUint16(2, payloadLength);

  if (payloadLength > 0 && frame.payload) {
    uint8.set(new Uint8Array(frame.payload), 4);
  }

  return buffer;
}

// Decode a protocol frame from an ArrayBuffer received
function decodeFrame(buffer) {
  const view = new DataView(buffer);
  const uint8 = new Uint8Array(buffer);

  if (buffer.byteLength < 4) {
    throw new Error("Buffer too short for protocol frame");
  }

  const version = (uint8[0] >> 4) & 0x0F;
  const control = uint8[0] & 0x0F;
  const opcode = uint8[1];
  const payloadLength = view.getUint16(2);

  if (4 + payloadLength > buffer.byteLength) {
    throw new Error("Payload length exceeds buffer size");
  }

  const payload = buffer.slice(4, 4 + payloadLength);
  return { version, control, opcode, payload };
}

// WebSocket client class implementing your protocol
export class WSClient {
  constructor(url, map) {
    this.ws = new WebSocket(url);
    this.ws.binaryType = "arraybuffer";
    this.map = map;

    this.ws.onopen = () => {
      console.log("WebSocket connected");
      this.sendMapDimension().then(dim => {
        console.log("Map dimension: ", dim);
        // Request map portion (x=0,y=0,width=10,height=5)
        this.sendReadMap(0, 0, dim.width, dim.height);
      });
    };

    this.ws.onmessage = (event) => {
      try {
        const frame = decodeFrame(event.data);
        if (frame.version !== PROTOCOL_VERSION) {
          console.warn("Unsupported protocol version:", frame.version);
          return;
        }
        this.handleMessage(frame);
      } catch (e) {
        console.error("Failed to decode message:", e);
      }
    };

    this.ws.onclose = () => {
      console.log("WebSocket closed");
    };

    this.ws.onerror = (e) => {
      console.error("WebSocket error", e);
    };

    this._updateMapPromise = null;
    this._updateMapTimeout = null;
    this._mapDimensionPromise = null;
    this._mapDimensionTimeout = null;
  }

  // Send a protocol frame over WebSocket
  sendFrame(frame) {
    const buffer = encodeFrame(frame);
    this.ws.send(buffer);
  }

  // Protocol methods

  sendMapDimension() {
    if (this._mapDimensionPromise) {
      return Promise.reject(new Error("Another map dimension request in progress"));
    }
    this.sendFrame({
      version: PROTOCOL_VERSION,
      control: CONTROL_QUERY,
      opcode: OPCODE_MAP_DIMENSION,
      payload: null,
    });

    return new Promise((resolve) => {
      this._mapDimensionPromise = resolve;

      // Optionally add a timeout to reject promise if no response
      this._mapDimensionTimeout = setTimeout(() => {
        if (this._mapDimensionPromise) {
          this._mapDimensionPromise(null);
          this._mapDimensionPromise = null;
        }
      }, 5000);
    });

  }

  sendReadMap(x, y, width, height) {
    if (x >= width || y >= height) {
      return Promise.reject(new Error("Out Of Bound coordinate for map update"));
    }
    const payload = new Uint8Array([x, y, width, height]);
    this.sendFrame({
      version: PROTOCOL_VERSION,
      control: CONTROL_QUERY,
      opcode: OPCODE_READ_MAP,
      payload: payload.buffer,
    });
  }

  sendUpdateMap(x, y, value) {
    if (this._updateMapPromise) {
      return Promise.reject(new Error("Another update map request in progress"));
    }

    if (x >= this.map.width || y >= this.map.height) {
      return Promise.reject(new Error("Out Of Bound coordinate for map update"));
    }

    const payload = new Int8Array([x, y, value]);

    this.sendFrame({
      version: PROTOCOL_VERSION,
      control: CONTROL_QUERY,
      opcode: OPCODE_UPDATE_MAP,
      payload: payload.buffer,
    });

    return new Promise((resolve) => {
      this._updateMapPromise = resolve;

      // Optionally add a timeout to reject promise if no response
      this._updateMapTimeout = setTimeout(() => {
        if (this._updateMapPromise) {
          this._updateMapPromise(false);
          this._updateMapPromise = null;
        }
      }, 5000);
    });
  }

  sendExit() {
    this.sendFrame({
      version: PROTOCOL_VERSION,
      control: CONTROL_QUERY,
      opcode: OPCODE_EXIT,
      payload: null,
    });
    this.ws.close();
  }

  // Handler for incoming protocol messages
  handleMessage(frame) {
    switch (frame.opcode) {
      case OPCODE_READ_MAP:
        if (frame.control === CONTROL_ANSWER) {
          this.handleReadMapResponse(frame.payload);
        }
        break;

      case OPCODE_ACK_UPDATE:
        if (this._updateMapPromise) {
          clearTimeout(this._updateMapTimeout);
          this._updateMapPromise(true);
          this._updateMapPromise = null;
        }
        break; 

      case OPCODE_MAP_DIMENSION:
        if (this._mapDimensionPromise) {
          clearTimeout(this._mapDimensionTimeout);
          const data = new Int8Array(frame.payload);
          if (data.length != 2) {
            console.error("Invalid map data received");
            this._mapDimensionPromise = null;
            return;
          }
          const width = data[0];
          const height = data[1];
          this._mapDimensionPromise({
            width: width,
            height: height
          });
          this._mapDimensionPromise = null;
        }
        break;

      case OPCODE_EXIT:
        console.log("Exit received from server. Closing connection.");
        this.ws.close();
        break;

      default:
        console.warn("Unknown opcode received:", frame.opcode);
    }
  }

  // Process Read Map response payload
  handleReadMapResponse(payload) {
    const data = new Int8Array(payload);
    if (data.length < 2) {
      console.error("Invalid map data received");
      return;
    }
    const width = data[0];
    const height = data[1];
    const tilemap = data.slice(2);

    if (tilemap.length !== width * height) {
      console.error("Map tile data size mismatch");
      return;
    }

    const map2D = [];
    for (let row = 0; row < height; row++) {
      const rowStart = row * width;
      const rowTiles = Array.from(tilemap.slice(rowStart, rowStart + width));
      map2D.push(rowTiles);
    }

    console.log("Map received:", { width, height, map2D });
    this.map.width = width;
    this.map.height = height;
    this.map.tiles = map2D;
  }
}
