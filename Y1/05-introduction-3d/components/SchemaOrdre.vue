<script setup lang="ts">
/**
 * Étape 0B : l'ordre des transformations, vu de dessus (X à droite,
 * Z vers le bas = vers nous).
 *   steps ≥ 1 : translate puis rotate  → le cube tourne sur lui-même
 *   steps ≥ 2 : rotate puis translate  → le cube tourne autour de l'origine
 *
 *   <SchemaOrdre :steps="$clicks" />
 */
withDefaults(defineProps<{ steps?: number }>(), { steps: 99 })

const R = 110          // distance de l'origine au cube (translation)
const C = 18           // demi-côté du cube
const A = 50           // angle de rotation montré, en degrés

// panneau A : origine et cube
const OA = { x: 70, y: 165 }
const CA = { x: OA.x + R, y: OA.y }

// panneau B : le cube a tourné autour de l'origine
const OB = { x: 470, y: 165 }
const rad = (A * Math.PI) / 180
const CB0 = { x: OB.x + R, y: OB.y }
const CB = { x: OB.x + R * Math.cos(rad), y: OB.y - R * Math.sin(rad) }

// arc le long du cercle de rayon R (B), et petit arc autour du cube (A)
const pt = (o: { x: number, y: number }, r: number, deg: number) => {
  const a = (deg * Math.PI) / 180
  return `${(o.x + r * Math.cos(a)).toFixed(1)} ${(o.y - r * Math.sin(a)).toFixed(1)}`
}
const arcB = `M${pt(OB, R, 14)} A${R} ${R} 0 0 0 ${pt(OB, R, 38)}`
const arcA = `M${pt(CA, 34, -30)} A34 34 0 1 0 ${pt(CA, 34, 210)}`
</script>

<template>
  <svg class="sch" viewBox="0 0 760 300" role="img" aria-label="Translate puis rotate, ou rotate puis translate">
    <defs>
      <marker id="ordre-head" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto-start-reverse">
        <path class="head" d="M0 0 L10 5 L0 10 z" />
      </marker>
    </defs>

    <!-- A : translate puis rotate -->
    <g class="st" :class="{ off: steps < 1 }">
      <text class="t" x="20" y="24">translate, puis rotate</text>
      <text class="mono" x="20" y="44">model = T · R</text>

      <line class="ax-x" :x1="OA.x" :y1="OA.y" :x2="OA.x + 40" :y2="OA.y" />
      <line class="ax-z" :x1="OA.x" :y1="OA.y" :x2="OA.x" :y2="OA.y + 40" />
      <text class="lab tx" :x="OA.x + 44" :y="OA.y + 4">X</text>
      <text class="lab tz" :x="OA.x - 4" :y="OA.y + 56">Z</text>
      <circle :cx="OA.x" :cy="OA.y" r="4" fill="#000" />
      <text class="sub" :x="OA.x" :y="OA.y - 10" text-anchor="middle">origine</text>

      <rect class="ghost" :x="CA.x - C" :y="CA.y - C" :width="2 * C" :height="2 * C" />
      <rect class="line" :x="CA.x - C" :y="CA.y - C" :width="2 * C" :height="2 * C"
        :transform="`rotate(${-A} ${CA.x} ${CA.y})`" style="fill: var(--ndp-sand)" />
      <path class="arr" :d="arcA" marker-end="url(#ordre-head)" />

      <text class="cap" x="180" y="290" text-anchor="middle">il tourne sur lui-même</text>
    </g>

    <!-- B : rotate puis translate -->
    <g class="st" :class="{ off: steps < 2 }">
      <text class="t" x="400" y="24">rotate, puis translate</text>
      <text class="mono" x="400" y="44">model = R · T</text>

      <circle class="ghost" :cx="OB.x" :cy="OB.y" :r="R" />
      <line class="ax-x" :x1="OB.x" :y1="OB.y" :x2="OB.x + 40" :y2="OB.y" />
      <line class="ax-z" :x1="OB.x" :y1="OB.y" :x2="OB.x" :y2="OB.y + 40" />
      <text class="lab tx" :x="OB.x + 44" :y="OB.y + 4">X</text>
      <text class="lab tz" :x="OB.x - 4" :y="OB.y + 56">Z</text>
      <circle :cx="OB.x" :cy="OB.y" r="4" fill="#000" />
      <text class="sub" :x="OB.x" :y="OB.y - 10" text-anchor="middle">origine</text>

      <rect class="ghost" :x="CB0.x - C" :y="CB0.y - C" :width="2 * C" :height="2 * C" />
      <rect class="line" :x="CB.x - C" :y="CB.y - C" :width="2 * C" :height="2 * C"
        :transform="`rotate(${-A} ${CB.x} ${CB.y})`" style="fill: var(--ndp-sand)" />
      <path class="arr" :d="arcB" marker-end="url(#ordre-head)" />

      <text class="cap" x="580" y="290" text-anchor="middle">il tourne autour de l'origine</text>
    </g>

    <text class="sub" x="380" y="290" text-anchor="middle">vu de dessus</text>
  </svg>
</template>
