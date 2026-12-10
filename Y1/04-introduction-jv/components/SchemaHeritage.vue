<script setup lang="ts">
/**
 * Pokémon, étape 11 : l'héritage.
 *   steps ≥ 1 : la classe mère
 *   steps ≥ 2 : deux filles qui « sont un » Pokémon
 *   steps ≥ 3 : ce que chacune remplace
 *
 *   <SchemaHeritage :steps="$clicks" />
 */
withDefaults(defineProps<{ steps?: number }>(), { steps: 99 })

const filles = [
  { x: 110, n: 'Dracaufeu', s: 'solide, mais lent' },
  { x: 430, n: 'Pikachu', s: 'fragile, mais rapide' },
]
</script>

<template>
  <svg class="sch" viewBox="0 0 760 300" role="img" aria-label="Dracaufeu et Pikachu héritent de Pokemon et remplacent computeStats">
    <defs>
      <marker id="he-head" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="6" markerHeight="6" orient="auto">
        <path class="head" d="M0 0L10 5L0 10z" />
      </marker>
    </defs>

    <g class="st" :class="{ off: steps < 1 }">
      <rect class="box" x="235" y="10" width="290" height="112" />
      <rect x="235" y="10" width="290" height="28" style="fill: var(--ndp-ink)" />
      <text class="mono" x="380" y="29" text-anchor="middle" style="fill: #fff; font-size: 15px; font-weight: 700">Pokemon</text>
      <text class="mono" x="250" y="60" style="font-size: 13px">name, level, moves, hp...</text>
      <text class="mono" x="250" y="82" style="font-size: 13px">getHp(), setHp(), displayState()</text>
      <text class="mono" x="250" y="106" style="font-size: 13px; font-weight: 700">computeStats()</text>
      <text class="sub" x="540" y="30">la mère</text>
    </g>

    <g v-for="f in filles" :key="f.n">
      <g class="st" :class="{ off: steps < 2 }">
        <path class="arr" :d="`M${f.x + 110} 195 L${f.x < 300 ? 310 : 450} 128`" marker-end="url(#he-head)" />
        <rect class="box" :x="f.x" y="198" width="220" height="80" style="stroke: var(--ndp-orange)" />
        <rect :x="f.x" y="198" width="220" height="28" style="fill: var(--ndp-orange)" />
        <text class="mono" :x="f.x + 110" y="217" text-anchor="middle" style="fill: #fff; font-size: 15px; font-weight: 700">{{ f.n }}</text>
      </g>
      <g class="st" :class="{ off: steps < 3 }">
        <text class="mono" :x="f.x + 14" y="247" style="font-size: 13px; font-weight: 700">computeStats()</text>
        <text class="sub" :x="f.x + 14" y="266">{{ f.s }}</text>
      </g>
    </g>
    <text class="lab st" :class="{ off: steps < 2 }" x="380" y="172" text-anchor="middle">est un</text>
  </svg>
</template>
