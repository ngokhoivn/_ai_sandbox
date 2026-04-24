// DI Factory: Janma_Vaca_Synth - Shakti-Pravaha (Axiom 42)
module.exports = function Janma_Vaca_Synth(SrotraPeshana, shakti_pravaha) {
    let vaca_pravaha = null;
    let kala_avastha = 0; // Continuous phase state for seamless vibration
    
    // Guard-First Pattern: Membrane validation (Axiom 13)
    if (typeof shakti_pravaha !== 'function') {
        return { ghosha: function(axes, totalTension) {} }; 
    }

    // [INV-DEPENDENCY-001] Zero-Library: Using ALSA 'aplay' for raw audio flow
    vaca_pravaha = shakti_pravaha('aplay', ['-c', '1', '-t', 'raw', '-r', '8000', '-f', 'S16_LE']);
    
    vaca_pravaha.on('error', (err) => {
        console.error('\n[VACA] GHO_BHRAMA: Vaca-Marga Disconnected! (aplay not found)');
        vaca_pravaha = null;
    });

    return {
        /**
         * Converts Tensegrity-Dukkha into Dhvani-Dhara (PCM Stream)
         * I/O Handler utilizing Yantra-Ganita.
         * @param {Array<number>} axes - 10-Axis Tension (-127 to +127)
         * @param {number} totalTension - Purna-Gharshana (0-500)
         */
        ghosha: function(axes, totalTension) {
            if (!vaca_pravaha || vaca_pravaha.stdin.writableEnded) return;

            // Yantra-Ganita: Pure DSP Logic
            const { dhvani_dhara, kala_avastha_para } = SrotraPeshana.Srotra_Tensegrity_Udaya(
                axes, 
                totalTension, 
                kala_avastha
            );
            
            kala_avastha = kala_avastha_para;

            // Transmitting Dhvani-Dhara to ALSA Marga
            vaca_pravaha.stdin.write(dhvani_dhara);
        }
    };
};
