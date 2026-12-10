<script setup lang="ts">
/**
 * Fin du module 00 : le point d'arrivée, un cube en vraie perspective.
 * Les positions sont CALCULÉES comme dans le programme : lookAt, puis
 * division par la distance (fov 45°), puis viewport. Rien n'est dessiné
 * à la main.
 *   steps 0  : les 8 sommets projetés
 *   steps ≥ 1 : les arêtes (fil de fer, étape 1B)
 *   steps ≥ 2 : les faces visibles, couleurs de COULEURS_FACES (étape 1C)
 *   steps ≥ 3 : les lignes de fuite, les arêtes parallèles se rejoignent
 *
 *   <SchemaCubePerspective :steps="$clicks" />
 */
type V = [number, number, number]

withDefaults(defineProps<{ steps?: number }>(), { steps: 99 })

const sub = (a: V, b: V): V => [a[0] - b[0], a[1] - b[1], a[2] - b[2]]
const dot = (a: V, b: V) => a[0] * b[0] + a[1] * b[1] + a[2] * b[2]
const cross = (a: V, b: V): V => [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]]
const norm = (a: V): V => { const l = Math.hypot(...a); return [a[0] / l, a[1] / l, a[2] / l] }

// mêmes données que le code (cube_1c_faces)
const SOMMETS: V[] = [
  [-1, -1, 1], [1, -1, 1], [-1, 1, 1], [1, 1, 1],
  [-1, -1, -1], [1, -1, -1], [-1, 1, -1], [1, 1, -1],
]
const FACES = [[0, 1, 3, 2], [5, 4, 6, 7], [1, 5, 7, 3], [4, 0, 2, 6], [2, 3, 7, 6], [4, 5, 1, 0]]
const NORMALES: V[] = [[0, 0, 1], [0, 0, -1], [1, 0, 0], [-1, 0, 0], [0, 1, 0], [0, -1, 0]]
const COULEURS = [[0.3, 0.6, 1], [1, 0.3, 0.3], [0.3, 1, 0.3], [1, 1, 0.3], [1, 0.5, 0], [0.7, 0.3, 1]]
  .map(c => `rgb(${c.map(k => Math.round(k * 255)).join(',')})`)
const ARETES = [
  [0, 1], [1, 3], [3, 2], [2, 0],
  [4, 5], [5, 7], [7, 6], [6, 4],
  [0, 4], [1, 5], [2, 6], [3, 7],
]

// caméra : lookAt(œil, origine, haut = Y), comme glm::lookAt
const OEIL: V = [2.7, 1.6, 2.3]
const f = norm(sub([0, 0, 0], OEIL))
const s = norm(cross(f, [0, 1, 0]))
const u = cross(s, f)
const vue = (p: V): V => { const q = sub(p, OEIL); return [dot(s, q), dot(u, q), -dot(f, q)] }

// perspective : x / distance, puis viewport (y de l'écran vers le bas)
// (CX, CY et l'échelle sont choisis pour que les points de fuite tiennent dans le cadre)
const CX = 334, CY = 135
const K = 101 / Math.tan((45 / 2) * Math.PI / 180) // demi-hauteur 101 px pour fov 45°
const ecran = (v: V) => ({ x: CX + K * v[0] / -v[2], y: CY - K * v[1] / -v[2] })

const P = SOMMETS.map(p => ecran(vue(p)))

// une face est visible si sa normale regarde l'œil
const visible = FACES.map((fc, i) => {
  const c = fc.reduce<V>((a, k) => [a[0] + SOMMETS[k][0] / 4, a[1] + SOMMETS[k][1] / 4, a[2] + SOMMETS[k][2] / 4], [0, 0, 0])
  return dot(NORMALES[i], sub(OEIL, c)) > 0
})
const faces = FACES.map((fc, i) => ({ i, pts: fc.map(k => `${P[k].x},${P[k].y}`).join(' ') }))
  .filter(fc => visible[fc.i])

// une arête est visible si elle borde au moins une face visible
const surFace = (a: number, b: number, fc: number[]) =>
  fc.some((k, j) => (k === a && fc[(j + 1) % 4] === b) || (k === b && fc[(j + 1) % 4] === a))
const aretes = ARETES.map(([a, b]) => ({ a, b, vue: FACES.some((fc, i) => visible[i] && surFace(a, b, fc)) }))
// un sommet est caché s'il n'appartient à aucune face visible (le 4, ici)
const cache = P.map((_, k) => !FACES.some((fc, i) => visible[i] && fc.includes(k)))

// numéros : poussés vers l'extérieur, depuis le centre projeté
const C0 = ecran(vue([0, 0, 0]))
const etiquette = (i: number) => {
  const dx = P[i].x - C0.x, dy = P[i].y - C0.y, l = Math.hypot(dx, dy) || 1
  return { x: P[i].x + 16 * dx / l, y: P[i].y + 16 * dy / l + 4 }
}

// point de fuite d'une direction d : la projection d'un point « à l'infini »
const fuite = (d: V) => { const v = [dot(s, d), dot(u, d), -dot(f, d)] as V; return ecran(v) }
const FAMILLES = [
  { d: [1, 0, 0] as V, aretes: [[0, 1], [2, 3], [4, 5], [6, 7]], cls: 'ax-x', t: 'tx' },
  { d: [0, 0, -1] as V, aretes: [[0, 4], [1, 5], [2, 6], [3, 7]], cls: 'ax-z', t: 'tz' },
  { d: [0, -1, 0] as V, aretes: [[2, 0], [3, 1], [6, 4], [7, 5]], cls: 'ax-y', t: 'ty' },
].map(fm => {
  const pf = fuite(fm.d)
  // chaque arête prolongée jusqu'au point de fuite, depuis son extrémité la plus éloignée de lui
  const loin = (a: number, b: number) =>
    Math.hypot(P[a].x - pf.x, P[a].y - pf.y) > Math.hypot(P[b].x - pf.x, P[b].y - pf.y) ? a : b
  const lignes = fm.aretes.map(([a, b]) => { const k = loin(a, b); return { x: P[k].x, y: P[k].y, x2: pf.x, y2: pf.y } })
  const dedans = pf.x > 10 && pf.x < 750 && pf.y > 20 && pf.y < 262
  return { ...fm, pf, lignes, dedans }
})
</script>

<template>
  <svg class="sch" viewBox="0 0 760 300" role="img" aria-label="Un cube en perspective : sommets, arêtes, faces, lignes de fuite">
    <defs>
      <clipPath id="persp-cadre"><rect x="0" y="0" width="760" height="268" /></clipPath>
    </defs>

    <!-- lignes de fuite, sous le cube -->
    <g class="st" :class="{ off: steps < 3 }" clip-path="url(#persp-cadre)">
      <g v-for="fm in FAMILLES" :key="fm.cls">
        <line v-for="(l, j) in fm.lignes" :key="j" :class="fm.cls"
          :x1="l.x" :y1="l.y" :x2="l.x2" :y2="l.y2"
          style="stroke-width: 1; stroke-dasharray: 5 4; opacity: .7" />
        <g v-if="fm.dedans">
          <circle :cx="fm.pf.x" :cy="fm.pf.y" r="4.5" :class="fm.t" />
          <text class="sub" :x="fm.pf.x" :y="fm.pf.y - 10" text-anchor="middle">point de fuite</text>
        </g>
      </g>
    </g>

    <!-- faces visibles -->
    <g class="st" :class="{ off: steps < 2 }">
      <polygon v-for="fc in faces" :key="fc.i" :points="fc.pts" :style="{ fill: COULEURS[fc.i] }" />
    </g>

    <!-- arêtes -->
    <g class="st" :class="{ off: steps < 1 }">
      <!-- une fois les faces remplies, ce qui est derrière disparaît -->
      <line v-for="(e, i) in aretes" :key="i" :class="[e.vue ? 'line' : 'ghost', { off: !e.vue && steps >= 2 }]"
        class="st" :x1="P[e.a].x" :y1="P[e.a].y" :x2="P[e.b].x" :y2="P[e.b].y" />
    </g>

    <!-- sommets -->
    <g v-for="(p, i) in P" :key="'s' + i" class="st" :class="{ off: cache[i] && steps >= 2 }">
      <circle :cx="p.x" :cy="p.y" r="4" class="dot" />
      <!-- pastille blanche : le numéro reste lisible posé sur une face -->
      <circle :cx="etiquette(i).x" :cy="etiquette(i).y - 4.5" r="8.5" fill="#fff" />
      <text class="lab" :x="etiquette(i).x" :y="etiquette(i).y" text-anchor="middle">{{ i }}</text>
    </g>

    <text class="cap" x="20" y="294">
      <tspan v-if="steps < 1">Les 8 sommets, passés par model, view, projection : 8 points à l'écran.</tspan>
      <tspan v-else-if="steps < 2">On relie les sommets : le fil de fer.</tspan>
      <tspan v-else-if="steps < 3">Les faces tournées vers la caméra sont remplies, les autres sont cachées.</tspan>
      <tspan v-else>Les arêtes parallèles se rejoignent au loin : c'est la division par w.</tspan>
    </text>
  </svg>
</template>
