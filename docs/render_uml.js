const https = require('https');
const fs = require('fs');
const zlib = require('zlib');
const path = require('path');

function encode(text) {
    const data = zlib.deflateRawSync(text, { level: 9 });
    return data.toString('base64').replace(/\+/g, '-').replace(/\//g, '_').replace(/=/g, '');
}

function download(url, filepath) {
    return new Promise((resolve, reject) => {
        https.get(url, res => {
            if (res.statusCode !== 200) { reject(new Error('Status: ' + res.statusCode)); return; }
            const file = fs.createWriteStream(filepath);
            res.pipe(file);
            file.on('finish', () => { file.close(); resolve(); });
        }).on('error', reject);
    });
}

const dir = 'd:/ruanjiangongcheng/ProjectMorpion/docs';
const files = ['use_case.puml', 'class_diagram.puml', 'sequence_diagram.puml'];
const baseUrl = 'https://www.plantuml.com/plantuml/png/';

(async () => {
    for (const f of files) {
        const content = fs.readFileSync(path.join(dir, f), 'utf-8');
        const encoded = encode(content);
        const url = baseUrl + encoded;
        const outFile = path.join(dir, f.replace('.puml', '.png'));
        console.log('Downloading ' + f.replace('.puml', '.png') + '...');
        await download(url, outFile);
        console.log('  Saved!');
    }
    console.log('All UML diagrams generated!');
})().catch(e => console.error(e));
