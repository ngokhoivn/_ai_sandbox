// @dukkha: Băm khuôn mặt thành Ojas (A45: nén về 1 số nguyên duy nhất)
// Input: YOLO bounding box {w, h}, kích thước frame
// Output: ojas ∈ [-128..127]
function computeOjas(bbox, frameWidth, frameHeight) {
    const faceArea = bbox.w * bbox.h;
    const frameArea = frameWidth * frameHeight;
    const ratio = faceArea / frameArea;
    // ratio > 0.1 = mặt gần = Ojas dương (được ăn)
    // ratio < 0.02 = mặt xa = Ojas âm (đói)
    const ojas = Math.floor((ratio - 0.05) * 255 * 2);
    return Math.max(-128, Math.min(127, ojas));
}
module.exports = { computeOjas };
