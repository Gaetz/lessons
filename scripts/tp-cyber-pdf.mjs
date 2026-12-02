#!/usr/bin/env node
/**
 * PDF du TP d'ingénierie sociale de Y1/02-cybersecurite.
 *
 *   node scripts/tp-cyber-pdf.mjs
 *
 * Lit   Y1/02-cybersecurite/tp-ingenierie-sociale-artfx.md
 *       Y1/02-cybersecurite/fiches-tp-ingenierie-sociale-artfx.md
 * Écrit, à côté :
 *       tp-ingenierie-sociale-artfx.pdf    le TP entier
 *       fiche-1-etude-prealable.pdf        \
 *       fiche-2-preparation.pdf             } le fichier des fiches, découpé
 *       fiche-3-exploitation.pdf           /
 *
 * Découpage des fiches : chaque PDF reprend l'en-tête commun du fichier
 * (rappel permanent + répartition des objectifs par groupe), puis sa partie
 * « # FICHE n ». Le « # Débrief final » est rattaché à la fiche 3.
 * Les .md ne sont pas modifiés.
 *
 * Même charte que scripts/docs-pdf.mjs, dont le CSS est relu tel quel.
 * playwright-chromium vient du node_modules d'une leçon Slidev (04),
 * markdown-it du store pnpm.
 */
import { readFile, writeFile, readdir, rm } from 'node:fs/promises'
import { join, dirname } from 'node:path'
import { pathToFileURL, fileURLToPath } from 'node:url'
import { createRequire } from 'node:module'

const root = join(dirname(fileURLToPath(import.meta.url)), '..')
const dir = join(root, 'Y1', '02-cybersecurite')

const docsPdf = await readFile(join(root, 'scripts', 'docs-pdf.mjs'), 'utf8')
const CSS = docsPdf.match(/const CSS = `([\s\S]*?)`/)[1]

const req = createRequire(join(root, 'Y1', '04-introduction-3d', 'package.json'))
const { chromium } = req('playwright-chromium')
const pnpmStore = join(root, 'node_modules', '.pnpm')
const mdDir = (await readdir(pnpmStore)).find(d => /^markdown-it@\d/.test(d))
if (!mdDir) { console.error('markdown-it introuvable dans le store pnpm'); process.exit(1) }
const MarkdownIt = req(join(pnpmStore, mdDir, 'node_modules', 'markdown-it'))
const md = new MarkdownIt({ html: true, linkify: false, typographer: false })

// --- Sources ---------------------------------------------------------------
const lire = async f => (await readFile(join(dir, f), 'utf8')).replace(/\r\n/g, '\n')
const tp = await lire('tp-ingenierie-sociale-artfx.md')
const fiches = await lire('fiches-tp-ingenierie-sociale-artfx.md')

const sansHr = s => s.replace(/^\s*---\s*$/gm, '').replace(/\n{3,}/g, '\n\n').trim()
const parties = fiches.split(/^(?=# )/m)
const entete = parties[0].replace(/^# .*\n/, '').trimStart()   // rappel + répartition
const partie = debut => {
  const p = parties.find(x => x.startsWith(debut))
  if (!p) { console.error(`partie « ${debut} » introuvable dans le fichier des fiches`); process.exit(1) }
  return p
}

const ficheMd = (n, titre, suite = '') => {
  const corps = partie(`# FICHE ${n}`).split('\n').slice(1).join('\n')   // titre remplacé
  return sansHr(`# Fiche ${n} — ${titre}

> **TP Ingénierie sociale — cible : ARTFX.** Fiche ${n} sur 3.
>
${entete}

${corps}
${suite.replace(/^# /m, '## ')}`)
}

const docs = [
  ['tp-ingenierie-sociale-artfx', tp],
  ['fiche-1-etude-prealable', ficheMd(1, 'Étude préalable')],
  ['fiche-2-preparation', ficheMd(2, 'Préparation')],
  ['fiche-3-exploitation', ficheMd(3, 'Exploitation', partie('# Débrief final'))],
]

// --- Rendu -----------------------------------------------------------------
const browser = await chromium.launch()
const page = await browser.newPage()
const tmp = join(dir, '.apercu-pdf.html')
for (let [nom, src] of docs) {
  // Dans un encadré, chaque ligne « > **Libellé :** … » devient son propre paragraphe
  src = src.replace(/^(>.*\S.*)\n(?=> \*\*)/gm, '$1\n>\n')
  const html = `<!doctype html><html><head><meta charset="utf-8">
    <style>${CSS}</style></head><body>${md.render(src)}</body></html>`
  await writeFile(tmp, html)
  await page.goto(pathToFileURL(tmp).href, { waitUntil: 'networkidle' })
  await page.pdf({
    path: join(dir, nom + '.pdf'),
    format: 'A4',
    printBackground: true,
    displayHeaderFooter: true,
    headerTemplate: '<span></span>',
    footerTemplate: `<div style="width:100%; font-size:7pt; color:#888;
        font-family: Arial; padding: 0 1.8cm; display:flex; justify-content:space-between;">
        <span>Cybersécurité — BTS SIO SLAM, NDP &times; ARTFX</span>
        <span><span class="pageNumber"></span> / <span class="totalPages"></span></span></div>`,
    margin: { top: '2cm', bottom: '2.2cm', left: '0', right: '0' },
  })
  console.log('pdf :', nom + '.pdf')
}
await rm(tmp, { force: true })
await browser.close()
