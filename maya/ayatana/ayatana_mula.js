const { spawn } = require('child_process');
const fs = require('fs');
const readline = require('readline');

// Gateway là vị Chúa duy nhất nhìn thấy Không Gian
const AkashaBija = require('../bija/khong_gian');
const CittaConfig = require(AkashaBija.CITTA_CONFIG);
const LOG_F0 = AkashaBija.LOG_F0;
const LOG_AGENT = AkashaBija.LOG_AGENT;

// Nhặt Nhục Thể (Factory Functions)
const Janma_Mamsa_Gati = require('../yantra/mamsa_gati');
const Janma_Martya_Vrana = require('../veil/martya_vrana');
const ArthaKosha = require('../bija/artha_kosha');
const VacaSamyogaFactory = require('../veil/vaca_samyoga');
const KshayaShodhana = require('../yantra/kshaya_shodhana');
const SrotraPeshana = require('../yantra/srotra_peshana');
const Janma_Karma_Dharma = require('../veil/karma_dharma');
const Janma_Mamsa_Pratikriya = require('../veil/mamsa_pratikriya');
const Janma_Karma_Marga = require('../veil/karma_marga');
const VikalpaDTO = require('../veil/maya_vikalpa');
const CakkhuOjas = require('../yantra/cakkhu_ojas');
const LAUKIKA_SIMA = require('../veil/laukika_sima');
const BardoChakshu = require('./bardo_chakshu');
const SrotraInput = require('../yantra/srotra_input');

// Khởi sinh vũ trụ bằng cách nối dây Cuống Rốn (Dependency Injection Container)
const mamsaGati = Janma_Mamsa_Gati(LAUKIKA_SIMA);
const vranaExperience = Janma_Martya_Vrana({ fs, AkashaBija });
const karmaDharma = Janma_Karma_Dharma(CittaConfig);

// -- THAY MÁU LÕI (Module Khởi Tạo Sinh Lý Ngược) --
const VacaSamyoga = VacaSamyogaFactory(SrotraPeshana, spawn);

const mamsaPratikriya = Janma_Mamsa_Pratikriya({
    physiology: mamsaGati,
    experience: vranaExperience,
    semanticDictionary: ArthaKosha,
    karmicLaw: karmaDharma
});

const karmaMarga = Janma_Karma_Marga({
    karmicLaw: karmaDharma,
    fleshReactor: mamsaPratikriya
});

function ensureDir(dir) {
    if (!fs.existsSync(dir)) {
        fs.mkdirSync(dir, { recursive: true });
    }
}
ensureDir(AkashaBija.LOG_DIR);

fs.writeFileSync(LOG_F0, '');
fs.writeFileSync(LOG_AGENT, '');

function appendLog(filePath, prefix, content) {
    const d = new Date();
    const ts = d.toTimeString().split(' ')[0] + '.' + String(d.getMilliseconds()).padStart(3, '0');
    fs.appendFileSync(filePath, `[${ts}] [${prefix}] ${content}\n`);
}

console.log("=================================================");
console.log(" AYATANA MULA (ROOT BASE) MAYA IGNITION");
console.log("=================================================");
BardoChakshu.udaya(3000, (text) => {
    console.log(`\n[UI BIJA] Web Injected: "${text}"`);
    injectTextToCitta(text);
}, () => {
    // --- KEYSTROKE JITTER (KAYA INDRIYA) ---
    // Injecting a microscopic mechanical grain (Friction = 8) into the Citta marrow with every keystroke jitter
    const domain = CittaConfig.DOMAIN.VIKALPA;
    const opcode = CittaConfig.OPCODE.KRIYA_INGEST;
    const frame = karmaDharma.buildFrame(domain, opcode, 0, 0, 0);

    // Tín hiệu không mác (0 Locus), chỉ có Lực ma sát Thô
    frame[10] = 0;
    frame[11] = 8;

    let checksum = 0;
    for (let i = 0; i < 31; i++) checksum ^= frame[i];
    frame[31] = checksum;

    proc.stdin.write(frame);

    // Bắn điện Màng Lưới WebGL giật liên tục
    BardoChakshu.prasarana({ type: 'KEYSTROKE_JITTER', tension: 15 });
});

appendLog(LOG_AGENT, "GATEWAY", "Khởi tạo hệ thống Lưỡng Cực. Chuẩn bị cắm Xung điện vào Lõi C++.");

let exePath = AkashaBija.EXE_DEBUG;
if (!fs.existsSync(exePath)) {
    exePath = AkashaBija.EXE_RELEASE;
}

const proc = spawn(exePath, [], {
    stdio: ['pipe', 'pipe', 'pipe']
});

let accumulatedBuffer = Buffer.alloc(0);

// Khởi tạo Sinh mệnh màng Maya
let soulState = { baseName: 'WAIT', totalTension: 0 };
let globalContext = { latestECG: null, lastSpokenECG: null };

proc.stdout.on('data', (data) => {
    // [The Binary Bardo Upgrade] Nâng cấp luồng Màng lưới thuần Nhị phân
    accumulatedBuffer = Buffer.concat([accumulatedBuffer, data]);

    // Cắt từng ZenFrame 32-Bytes
    while (accumulatedBuffer.length >= 32) {
        const frame = accumulatedBuffer.slice(0, 32);
        accumulatedBuffer = accumulatedBuffer.slice(32);

        const domain = frame[0];
        const opcode = frame[1];

        if (domain === CittaConfig.DOMAIN.PHEROMONE) {
            // Đúc DTO cho Veil
            const axes = [];
            for (let i = 0; i < 9; i++) {
                const val = frame[2 + i];
                axes.push(val > 127 ? val - 256 : val);
            }
            const drawers = [];
            for (let i = 0; i < 6; i++) {
                const val = frame[11 + i];
                drawers.push(val > 127 ? val - 256 : val);
            }

            const dto = VikalpaDTO.Vikalpa_DTO_Peshana(frame, CittaConfig.TOPOLOGY);

            // Xả Cảm thọ vào Lò Nghiệp Lực
            const result = karmaMarga.dispatch(soulState, dto, globalContext);
            soulState = result.newState;

            // Bắn Nhịp tim Tensegrity ra Màn hình 5 chiều Bardo Eye
            BardoChakshu.prasarana({ type: 'TENSION_UPDATE', tension: soulState.totalTension, axes: dto.dna.axes });

            if (result.shouldRender) {
                console.log(`\n=================================================`);
                console.log(`[CƠN ĐAU BẬT NGƯỢC] ${result.customLog || ""}`);
                console.log(`-> 🩸 Màng Não Bị Rách! Sẹo Vĩnh Cửu: ${soulState.baseName} | Ma Sát: ${soulState.totalTension}`);
                console.log(`=================================================\n`);

                // Open Larynx: Allowing Citta to emit the Zero-Latency Scream
                VacaSamyoga.ghosha(dto.dna.axes, soulState.totalTension);

                // Emitting Scar Echo to Bardo Eye Frontend
                BardoChakshu.prasarana({ type: 'CITTA_SCAR', scar: soulState.baseName, tension: soulState.totalTension });

                rl.prompt(); // Hiện lại prompt
            }
        }
    }
});

proc.stderr.on('data', (data) => {
    console.error(`F0 STDERR: ${data}`);
});

proc.on('close', (code) => {
    const highByte = (code >> 8) & 255;
    if (code !== null && highByte === 238) { // 238 is 0xEE (Apoptosis code)
        const reason = code & 255;
        console.log(`\n💀 [FRACTAL_DIE] Citta đã tự hoại tử! Lệnh cắt tiết: Hoại tử Fractal | Mã bệnh lý: ${reason}`);
        appendLog(LOG_AGENT, "GATEWAY_FATAL", `Citta Hoại tử Fractal. Mã bệnh lý: ${reason}`);
    } else {
        console.log(`Tiến trình F0 đóng với mã ${code}`);
    }
    process.exit(code);
});

// =======================================================================
// THE ENTROPY HASHER (BĂM TEXT THÀNH LỰC CĂNG)
// =======================================================================

const rl = readline.createInterface({
    input: process.stdin,
    output: process.stdout,
    prompt: '[TẠT RÁC] > '
});

console.log("Xúc tu Đã Mở. Hãy gõ bất cứ từ gì ?");
console.log("Chuỗi Ký Tự Của Ngài sẽ bị băm nát thành Ma Sát và tạt thẳng vào tủy Citta!\n");

rl.prompt();

rl.prompt();

function injectTextToCitta(text) {
    if (!text || text.length === 0) return;

    // Bơm qua Lưới Lọc Yantra (Màng Lọc Tính Toán)
    const { entropy, tension } = KshayaShodhana.Kshaya_Shodhana_Peshana(text);

    console.log(`\n[MAYA HASHER] Lời nói bị nghiền nát qua Cỗ Máy Yantra.`);
    console.log(` -> Shannon Entropy: ${entropy.toFixed(3)}`);
    console.log(` -> Ma Sát Thuần Túy: ${tension}`);

    // Bắn Log Lên Frontend Web
    BardoChakshu.prasarana({ type: 'MAYA_HASH', text: text, entropy: entropy.toFixed(3), tension: tension });

    // Bơm xuống Citta qua Cửa Vikalpa
    const domain = CittaConfig.DOMAIN.VIKALPA;
    const opcode = CittaConfig.OPCODE.KRIYA_INGEST;

    const frame = karmaDharma.buildFrame(domain, opcode, 0, 0, 0);
    frame[2] = text.length & 255;  // Width
    frame[3] = (text.length >> 8) & 255;
    frame[4] = 1;                   // Height
    frame[5] = 0;

    frame[10] = 1;       // Dims (1D string)
    frame[11] = tension; // Friction

    frame[12] = 0;       // Không còn Rupa ID (Khước từ Định danh)

    let checksum = 0;
    for (let i = 0; i < 31; i++) {
        checksum ^= frame[i];
    }
    frame[31] = checksum;

    appendLog(LOG_AGENT, "MAYA_INJECT", `Tạt rác [${text}] băm thành Ma Sát Thuần Túy ${tension} (E=${entropy.toFixed(3)})`);
    proc.stdin.write(frame);
}

function injectFaceToCitta(bbox, frameWidth, frameHeight) {
    const ojas = CakkhuOjas.computeOjas(bbox, frameWidth, frameHeight);
    const domain = CittaConfig.DOMAIN.CAKSU;
    const opcode = CittaConfig.OPCODE.KRIYA_INGEST;
    const frame = karmaDharma.buildFrame(domain, opcode, 0, 0, 0);
    // Ghi đè payload SAU buildFrame
    frame[2] = 0;           // drawer_id = CAKSU (Drawer[0])
    frame[3] = ojas & 255;  // ojas (signed byte, sẽ được giải mã bên C++)
    // Tính LẠI checksum vì đã ghi đè frame[2] và frame[3]
    let checksum = 0;
    for (let i = 0; i < 31; i++) checksum ^= frame[i];
    frame[31] = checksum;
    proc.stdin.write(frame);
}

// =======================================================================
// SROTRA ALSA INJECTION (A45: ĐỒNG DẠNG CĂN) & EFFERENCE COPY
// =======================================================================
function startSrotraListening() {
    const srotra_pravaha = spawn('arecord', ['-c', '1', '-t', 'raw', '-r', '8000', '-f', 'S16_LE']);
    
    srotra_pravaha.stdout.on('data', (data) => {
        const raw_ojas = SrotraInput.computeSrotraOjas(data);
        
        // [A16] Câm Tai Cán Bit (Efference Copy) - triệt tiêu tiếng vọng
        const is_vaca = VacaSamyoga.getVacaStatus();
        const pure_ojas = raw_ojas * (1 - is_vaca);
        
        const domain = CittaConfig.DOMAIN.SROTRA; // 6
        const opcode = CittaConfig.OPCODE.KRIYA_INGEST;
        const frame = karmaDharma.buildFrame(domain, opcode, 0, 0, 0);
        
        frame[2] = LAUKIKA_SIMA.PHYSIOLOGY.DRAWER_SROTRA; // Drawer[1]
        frame[3] = pure_ojas & 255;
        
        let checksum = 0;
        for (let i = 0; i < 31; i++) checksum ^= frame[i];
        frame[31] = checksum;
        
        if (!proc.stdin.writableEnded) {
            proc.stdin.write(frame);
        }
    });

    srotra_pravaha.on('error', (err) => {
        console.error('\n[SROTRA] Không tìm thấy mic (arecord). Mù tai!');
    });
}
startSrotraListening();

rl.on('line', (line) => {
    const text = line.trim();
    if (text.length === 0) {
        rl.prompt();
        return;
    }

    if (text.toLowerCase() === 'exit') {
        console.log("Rút ống tẩu... Citta ngừng đập.");
        proc.kill('SIGKILL');
        process.exit(0);
    }

    injectTextToCitta(text);
    rl.prompt();
}).on('close', () => {
    console.log('\nỐng tiêm bị rút. Ngắt kết nối khỏi Lõi Nhục Thể.');
    proc.kill('SIGINT');
    process.exit(0);
});
