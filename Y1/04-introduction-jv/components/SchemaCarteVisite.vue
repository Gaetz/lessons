<script setup lang="ts">
/**
 * Pong, étape 1 : un pointeur est une carte de visite.
 *   steps ≥ 1 : la fenêtre est rangée chez SDL
 *   steps ≥ 2 : SDL nous donne une carte, `window`, qui y mène
 *   steps ≥ 3 : dans l'autre sens, `&event` est la carte de notre boîte
 *
 *   <SchemaCarteVisite :steps="$clicks" />
 */
withDefaults(defineProps<{ steps?: number }>(), { steps: 99 })
</script>

<template>
  <svg class="sch" viewBox="0 0 760 310" role="img" aria-label="La carte de visite window mène à la fenêtre rangée chez SDL ; la carte &event mène à notre boîte">
    <defs>
      <marker id="cv-head" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="5" markerHeight="5" orient="auto">
        <path class="head" d="M0 0L10 5L0 10z" />
      </marker>
    </defs>

    <rect x="10" y="30" width="330" height="270" rx="4" style="fill: #f6f6f2" />
    <rect x="420" y="30" width="330" height="270" rx="4" style="fill: #eef3f8" />
    <text class="t" x="26" y="20">Chez nous</text>
    <text class="t" x="436" y="20" style="fill: var(--ndp-blue)">Chez SDL</text>

    <!-- la fenêtre -->
    <g class="st" :class="{ off: steps < 1 }">
      <rect class="box" x="560" y="55" width="160" height="100" />
      <rect x="560" y="55" width="160" height="18" style="fill: var(--ndp-ink)" />
      <text x="568" y="68" style="font-size: 11px; font-weight: 700; fill: #fff">Pong</text>
      <text class="cap" x="640" y="120" text-anchor="middle">la vraie fenêtre</text>
    </g>

    <!-- window -->
    <g class="st" :class="{ off: steps < 2 }">
      <rect class="box" x="40" y="70" width="170" height="70" rx="5" style="stroke: var(--ndp-orange)" />
      <text class="mono" x="54" y="94" style="font-size: 14px; font-weight: 700">window</text>
      <text class="sub" x="54" y="114">« la fenêtre Pong</text>
      <text class="sub" x="54" y="128">se trouve là-bas »</text>
      <path class="arr" d="M210 105 L552 105" marker-end="url(#cv-head)" />
      <text class="lab" x="380" y="96" text-anchor="middle">mène à</text>
    </g>

    <!-- &event -->
    <g class="st" :class="{ off: steps < 3 }">
      <rect class="box" x="40" y="195" width="170" height="80" />
      <text class="mono" x="54" y="219" style="font-size: 14px; font-weight: 700">event</text>
      <text class="sub" x="54" y="240">notre boîte, que SDL</text>
      <text class="sub" x="54" y="254">doit remplir</text>
      <rect class="box" x="560" y="200" width="160" height="70" rx="5" style="stroke: var(--ndp-orange)" />
      <text class="mono" x="574" y="224" style="font-size: 14px; font-weight: 700">&amp;event</text>
      <text class="sub" x="574" y="244">« la boîte event</text>
      <text class="sub" x="574" y="258">se trouve là-bas »</text>
      <path class="arr" d="M560 235 L218 235" marker-end="url(#cv-head)" />
      <text class="lab" x="380" y="226" text-anchor="middle">mène à</text>
    </g>
  </svg>
</template>
