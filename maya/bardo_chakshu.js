const http = require('http');
const fs = require('fs');
const path = require('path');

let prekshakas = [];
let bija_dhara = null;
let kriya_dhara = null;

const server = http.createServer((req, res) => {
    if (req.method === 'POST' && req.url === '/inject') {
        let body = '';
        req.on('data', chunk => { body += chunk.toString(); });
        req.on('end', () => {
            if (bija_dhara) bija_dhara(body);
            res.writeHead(200);
            res.end();
        });
        return;
    }

    if (req.method === 'POST' && req.url === '/keystroke') {
        if (kriya_dhara) kriya_dhara();
        res.writeHead(200);
        res.end();
        return;
    }

    if (req.method === 'GET' && req.url === '/proxy_video') {
        const targetUrl = 'http://192.168.197.105:8080/video';
        http.get(targetUrl, (proxyRes) => {
            res.writeHead(proxyRes.statusCode, {
                ...proxyRes.headers,
                'Access-Control-Allow-Origin': '*'
            });
            proxyRes.pipe(res);
        }).on('error', (err) => {
            res.writeHead(500);
            res.end('Proxy Error');
        });
        return;
    }

    if (req.url === '/' || req.url === '/index.html') {
        const filePath = path.join(__dirname, 'cakkhu_veil.html');
        fs.readFile(filePath, (err, content) => {
            if (err) {
                res.writeHead(500);
                res.end('CAKKHU_BHRAMA: Failed to load cakkhu_veil.html');
            } else {
                res.writeHead(200, { 'Content-Type': 'text/html' });
                res.end(content, 'utf-8');
            }
        });
    } else if (req.url === '/stream') {
        res.writeHead(200, {
            'Content-Type': 'text/event-stream',
            'Cache-Control': 'no-cache',
            'Connection': 'keep-alive'
        });

        const Dharma = require('./maya_dharma');
        res.write(`data: ${JSON.stringify({ message: "connected", axisCount: Dharma.AXIS_COUNT, drawerCount: Dharma.DRAWER_COUNT })}\n\n`);
        prekshakas.push(res);

        req.on('close', () => {
            prekshakas = prekshakas.filter(client => client !== res);
        });
    } else {
        res.writeHead(404);
        res.end();
    }
});

function udaya(port = 3000, onInject = null, onKeystroke = null) {
    bija_dhara = onInject;
    kriya_dhara = onKeystroke;
    server.listen(port, () => {
        console.log(`👁️  [BARDO EYE] Chakshu-Indriya Opened. Visualization: http://localhost:${port}`);
    });
}

function prasarana(payload) {
    const dataString = JSON.stringify(payload);
    prekshakas.forEach(client => {
        client.write(`data: ${dataString}\n\n`);
    });
}

module.exports = {
    udaya,
    prasarana
};
