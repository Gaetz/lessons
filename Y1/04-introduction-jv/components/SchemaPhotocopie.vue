<script setup lang="ts">
/**
 * Pokémon : photocopie ou carte de visite.
 *   mode="copie" (étape 3)
 *     steps ≥ 1 : la fiche originale ; ≥ 2 : `=` la photocopie ; ≥ 3 : le coup touche la copie
 *   mode="carte" (étape 6)
 *     steps ≥ 1 : la fiche originale ; ≥ 2 : `&` donne sa carte ; ≥ 3 : le coup touche l'original
 *
 *   <SchemaPhotocopie :steps="$clicks" mode="copie" />
 */
withDefaults(defineProps<{ steps?: number; mode?: 'copie' | 'carte' }>(), { steps: 99, mode: 'copie' })
</script>

<template>
  <svg class="sch" viewBox="0 0 760 235" role="img"
    :aria-label="mode === 'copie' ? 'Le coup blesse la photocopie, la fiche originale garde ses 100 PV' : 'La carte mène à la fiche originale, qui est blessée'">
    <defs>
      <marker :id="`ph-${mode}`" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="5" markerHeight="5" orient="auto">
        <path class="head" d="M0 0L10 5L0 10z" />
      </marker>
    </defs>

    <!-- l'original -->
    <g class="st" :class="{ off: steps < 1 }">
      <text class="mono" x="130" y="22" text-anchor="middle" style="font-size: 15px; font-weight: 700">dracaufeu</text>
      <rect class="box" x="40" y="35" width="180" height="120" />
      <text class="cap" x="58" y="65">name : Dracaufeu</text>
      <text class="cap" x="58" y="90">speed : 50</text>
      <text v-if="mode === 'carte' && steps >= 3" class="cap" x="58" y="125" style="fill: #D62828; font-weight: 800; font-size: 17px">hp : 79</text>
      <text v-else class="cap" x="58" y="125" style="font-weight: 800; font-size: 17px">hp : 100</text>
      <text class="sub" x="130" y="176" text-anchor="middle">la fiche originale</text>
    </g>

    <!-- la photocopie -->
    <g v-if="mode === 'copie'" class="st" :class="{ off: steps < 2 }">
      <path class="arr" d="M228 95 L470 95" marker-end="url(#ph-copie)" />
      <text class="mono" x="350" y="84" text-anchor="middle" style="font-size: 14px">=</text>
      <text class="lab" x="350" y="116" text-anchor="middle">photocopie</text>
      <text class="mono" x="570" y="22" text-anchor="middle" style="font-size: 15px; font-weight: 700">deuxiemeAttaquant</text>
      <rect class="box" x="480" y="35" width="180" height="120" style="stroke-dasharray: 6 4" />
      <text class="cap" x="498" y="65">name : Dracaufeu</text>
      <text class="cap" x="498" y="90">speed : 50</text>
      <text class="cap" x="498" y="125" :style="steps >= 3 ? 'fill: #D62828; font-weight: 800; font-size: 17px' : 'font-weight: 800; font-size: 17px'">hp : {{ steps >= 3 ? 79 : 100 }}</text>
      <text class="sub" x="570" y="176" text-anchor="middle">une autre fiche</text>
    </g>

    <!-- la carte de visite -->
    <g v-else class="st" :class="{ off: steps < 2 }">
      <path class="arr" d="M480 95 L228 95" marker-end="url(#ph-carte)" />
      <text class="lab" x="350" y="84" text-anchor="middle">mène à</text>
      <text class="mono" x="570" y="22" text-anchor="middle" style="font-size: 15px; font-weight: 700">deuxiemeAttaquant</text>
      <rect class="box" x="480" y="60" width="180" height="70" rx="5" style="stroke: var(--ndp-orange)" />
      <text class="mono" x="498" y="88" style="font-size: 14px">&amp;dracaufeu</text>
      <text class="sub" x="498" y="111">l'adresse mémoire de la fiche</text>
      <text class="sub" x="570" y="176" text-anchor="middle">une carte de visite</text>
    </g>

    <g class="st" :class="{ off: steps < 3 }">
      <text class="cap" x="350" y="218" text-anchor="middle" style="fill: #D62828; font-weight: 800; font-size: 15px">
        {{ mode === 'copie' ? 'Le coup touche la copie. L\'original est intact.' : 'Le coup suit la carte. L\'original est blessé.' }}
      </text>
    </g>
  </svg>
</template>
