// pow.worker.js
importScripts('sha256.umd.min.js');

self.onmessage = async (e) => {
    const { challenge, difficulty } = e.data;

    const prefix = '0'.repeat(difficulty);
    let nonce = 0;

    while (true) {
        const input = challenge + nonce;
        const hash = await hashwasm.sha256(input);

        if (hash.startsWith(prefix)) {
            self.postMessage({
                nonce,
                hash,
            });
            return;
        }
        nonce++;
    }
};
