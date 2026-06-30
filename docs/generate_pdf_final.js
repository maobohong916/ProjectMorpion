const puppeteer = require('puppeteer');
const path = require('path');
const fs = require('fs');

const htmlPath = path.join(__dirname, '报告_完整.html');
const pdfPath = path.join(__dirname, '软件工程大作业报告.pdf');

(async () => {
    console.log('Launching headless browser...');
    const browser = await puppeteer.launch({
        headless: true,
        args: ['--no-sandbox', '--disable-setuid-sandbox']
    });

    const page = await browser.newPage();

    // Load the HTML file
    const htmlUrl = 'file://' + htmlPath.replace(/\\/g, '/');
    console.log('Loading: ' + htmlUrl);
    await page.goto(htmlUrl, { waitUntil: 'networkidle0', timeout: 30000 });

    // Wait for all images to load
    await page.evaluate(() => {
        return Promise.all(
            Array.from(document.images)
                .filter(img => !img.complete)
                .map(img => new Promise((resolve, reject) => {
                    img.onload = resolve;
                    img.onerror = resolve; // don't reject on image error
                }))
        );
    });

    console.log('Generating PDF...');
    await page.pdf({
        path: pdfPath,
        format: 'A4',
        printBackground: true,
        displayHeaderFooter: false,
        margin: {
            top: '25mm',
            bottom: '25mm',
            left: '25mm',
            right: '25mm'
        },
        preferCSSPageSize: true
    });

    await browser.close();
    console.log('PDF generated successfully: ' + pdfPath);
})().catch(err => {
    console.error('Error:', err);
    process.exit(1);
});
