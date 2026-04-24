const { spawn } = require('child_process');
const fs = require('fs');
const KhongGian = require('../bija/khong_gian');

const targetExe = KhongGian.EXE_DEBUG;

if (!fs.existsSync(targetExe)) {
    console.error(`[FATAL] Không tìm thấy Lõi C++ tại ${targetExe}. Vui lòng biên dịch (cmake / IDE) trước khi kích hoạt Màng!`);
    process.exit(1);
}


console.log("\n2. Khởi tạo Child Process...");
const kernel = spawn(targetExe, [], {
    stdio: ['pipe', 'pipe', 'pipe']
});

kernel.stderr.on('data', (data) => {
    console.error(`[F0 STDERR] ${data.toString('hex')}`);
});

kernel.stdout.on('data', (data) => {
    console.log(`[STDOUT Pheromone] Length: ${data.length} bytes`);
    console.log(`[STDOUT Pheromone] Hex String:`, data.toString('hex'));
    
    // Check if it's the expected pheromone [9, 3]
    if (data.length >= 2 && data[0] === 9 && data[1] === 3) {
        console.log("\n✅ XÁC NHẬN: F0 đã nhận lệnh và ném trả Pheromone [9, 3] thành công!");
    }
    
    // Đóng STDIN để Exit vòng lặp
    console.log("3. Ngắt Huyết Mạch (Đóng STDIN). F0 sẽ chìm vào giấc ngủ.");
    kernel.stdin.end();
});

kernel.on('close', (code) => {
    console.log(`[F0 Process] Terminated with code ${code.toString(16)}`);
});

// Bơm 32 byte
const frame = Buffer.alloc(32);
frame[0] = 9; // MANAS
frame[1] = 1; // SET_MANAS
frame[2] = 3; // REFLECT state
// frame[3..31] are 0 by default

console.log(`\nĐang bơm ZenFrame 32-bytes qua luồng STDIN...`);
console.log(`Hex Frame: ${frame.toString('hex')}`);

kernel.stdin.write(frame);

// TVN-EARTH-018
