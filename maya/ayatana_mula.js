// ayatana_mula.js (San Phẳng)
// Trạm Môn duy nhất mở Socket kết nối tới CittaCore. Không OOP, không DI Factory.

const { spawn } = require('child_process');
const readline = require('readline');
const BardoChakshu = require('./bardo_chakshu');
const Dharma = require('./maya_dharma');
const Yantra = require('./maya_yantra');

// Khởi tạo Larynx (Họng)
Yantra.initVaca();

// Khởi tạo Bardo WebGL GUI
BardoChakshu.udaya(3000, (payload) => {
    // Guard-First: Nếu là frame CAKSU
    if (payload.includes('"type":') && payload.includes('"CAKSU"')) {
        const match = payload.match(/"ojas":\s*(\d+)/);
        if (match) {
            const ojas = parseInt(match[1], 10);
            const frame = Dharma.buildFrame(Dharma.DOMAIN.CAKSU, Dharma.OPCODE.KRIYA_INGEST);
            frame[2] = 0; // drawer_id = 0 (CAKSU)
            frame[3] = ojas & 255; // raw_ojas
            
            let checksum = 0;
            for (let i = 0; i < 31; i++) checksum ^= frame[i];
            frame[31] = checksum;
            
            proc.stdin.write(frame);
            BardoChakshu.prasarana({ type: 'CAKSU_INJECT', ojas: ojas });
            return;
        }
    }

    const text = payload;
    const { tension, entropy } = Yantra.hashTextToTension(text);
    BardoChakshu.prasarana({ type: 'MAYA_HASH', text, entropy: entropy.toFixed(3), tension });
    
    const frame = Dharma.buildFrame(Dharma.DOMAIN.VIKALPA, Dharma.OPCODE.KRIYA_INGEST);
    frame[2] = text.length & 255;
    frame[3] = (text.length >> 8) & 255;
    frame[4] = 1;
    frame[10] = 1;
    frame[11] = tension;
    
    let checksum = 0;
    for (let i = 0; i < 31; i++) checksum ^= frame[i];
    frame[31] = checksum;
    
    proc.stdin.write(frame);
}, () => {
    // Keystroke Jitter (Kaya friction)
    const frame = Dharma.buildFrame(Dharma.DOMAIN.VIKALPA, Dharma.OPCODE.KRIYA_INGEST);
    frame[10] = 0;
    frame[11] = 8;
    let checksum = 0;
    for (let i = 0; i < 31; i++) checksum ^= frame[i];
    frame[31] = checksum;
    proc.stdin.write(frame);
    BardoChakshu.prasarana({ type: 'KEYSTROKE_JITTER', tension: 15 });
});

// Chạy CittaCore (f0 đúc bởi AGNI)
const proc = spawn('./build/f0', [], { stdio: ['pipe', 'pipe', 'pipe'] });

// Đọc Pheromone từ CittaCore (Stdout)
let accumulatedBuffer = Buffer.alloc(0);
proc.stdout.on('data', (data) => {
    accumulatedBuffer = Buffer.concat([accumulatedBuffer, data]);
    while (accumulatedBuffer.length >= 32) {
        const frame = accumulatedBuffer.slice(0, 32);
        accumulatedBuffer = accumulatedBuffer.slice(32);
        
        if (frame[0] === Dharma.DOMAIN.PHEROMONE) {
            const { axes, drawers, tension, activeCells } = Dharma.parsePheromone(frame);
            BardoChakshu.prasarana({ type: 'TENSION_UPDATE', tension, axes, drawers, activeCells });
            
            // Nếu đủ đau, hét lên (Vaca scream)
            if (tension > 50) { 
                Yantra.emitVacaScream(axes, tension);
                BardoChakshu.prasarana({ type: 'CITTA_SCAR', scar: 'PAIN', tension });
            }
        }
    }
});

proc.stderr.on('data', (data) => console.error(`CittaCore ERR: ${data}`));

proc.on('close', (code) => {
    const highByte = (code >> 8) & 255;
    if (code !== null && highByte === 238) {
        console.log(`\n💀 [FRACTAL_DIE] Citta hoại tử. Mã bệnh lý: ${code & 255}`);
    } else {
        console.log(`Tiến trình CittaCore đóng với mã ${code}`);
    }
    process.exit(code);
});

// Srotra ALSA Injection (Mic Tai)
const srotra_pravaha = spawn('arecord', ['-c', '1', '-t', 'raw', '-r', '8000', '-f', 'S16_LE']);
srotra_pravaha.stdout.on('data', (data) => {
    const raw_ojas = Yantra.computeSrotraOjas(data);
    const pure_ojas = raw_ojas * (1 - Yantra.getVacaStatus());
    
    const frame = Dharma.buildFrame(Dharma.DOMAIN.SROTRA, Dharma.OPCODE.KRIYA_INGEST);
    frame[2] = 1; // SROTRA Drawer = 1
    frame[3] = pure_ojas & 255;
    
    let checksum = 0;
    for (let i = 0; i < 31; i++) checksum ^= frame[i];
    frame[31] = checksum;
    
    if (!proc.stdin.writableEnded) proc.stdin.write(frame);
});
srotra_pravaha.on('error', () => console.error('\n[SROTRA] Mù tai (Không tìm thấy arecord).'));

// Băm Text Nhập từ Terminal
const rl = readline.createInterface({ input: process.stdin, output: process.stdout, prompt: '[TẠT RÁC] > ' });
rl.prompt();
rl.on('line', (line) => {
    const text = line.trim();
    if (text === 'exit') {
        proc.kill('SIGKILL');
        process.exit(0);
    }
    if (text.length > 0) {
        const { tension, entropy } = Yantra.hashTextToTension(text);
        const frame = Dharma.buildFrame(Dharma.DOMAIN.VIKALPA, Dharma.OPCODE.KRIYA_INGEST);
        frame[2] = text.length & 255;
        frame[3] = (text.length >> 8) & 255;
        frame[4] = 1;
        frame[10] = 1; 
        frame[11] = tension; 
        
        let checksum = 0;
        for (let i = 0; i < 31; i++) checksum ^= frame[i];
        frame[31] = checksum;
        
        proc.stdin.write(frame);
    }
    rl.prompt();
});
