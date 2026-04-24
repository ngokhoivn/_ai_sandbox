// dust_accumulator.js
// Tuân thủ Đạo luật Kyosei G-F-R-h (Tầng 1: Gate)
// Nhiệm vụ: Tích tụ Buffer và chỉ nhả ra khi đủ Atomic Size (32 bytes). Tuyệt đối cấm parse Logic ở đây!

const SAMSARA_ATOMIC_SIZE = 32; // [SAMSARA MŨI 3: ĐẠO LÝ ATOMICITY - 32 Bytes cứng]

class Rajas_Sanchaya_Gate {
    constructor() {
        this.accumulator = Buffer.alloc(0);
    }

    /**
     * Nhận chunk từ ống nước, xé thành các mảnh 32 Bytes
     * @param {Buffer} chunk 
     * @returns {Buffer[]} Mảng các Payload nguyên bản
     */
    ingest(chunk) {
        this.accumulator = Buffer.concat([this.accumulator, chunk]);
        const packets = [];

        while (this.accumulator.length >= SAMSARA_ATOMIC_SIZE) {
            const packet = this.accumulator.slice(0, SAMSARA_ATOMIC_SIZE);
            this.accumulator = this.accumulator.slice(SAMSARA_ATOMIC_SIZE);
            packets.push(packet);
        }

        return packets;
    }
}

module.exports = { Rajas_Sanchaya_Gate };
