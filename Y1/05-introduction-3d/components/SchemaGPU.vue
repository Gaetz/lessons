<script setup lang="ts">
/**
 * Étape 1F : qui fait quoi. Le C++ prépare et envoie, le GPU calcule.
 *   steps ≥ 1 : le CPU (mesh + 3 matrices)
 *   steps ≥ 2 : le vertex shader
 *   steps ≥ 3 : ce que le GPU fait seul (÷ w, viewport, Z-buffer)
 *   steps ≥ 4 : le fragment shader, puis les pixels
 *
 *   <SchemaGPU :steps="$clicks" />
 */
withDefaults(defineProps<{ steps?: number }>(), { steps: 99 })
</script>

<template>
  <svg class="sch" viewBox="0 0 760 270" role="img" aria-label="Le programme C++ envoie le mesh et les matrices, le GPU transforme les sommets puis colore les pixels">
    <defs>
      <marker id="gpu-head" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto-start-reverse">
        <path class="head" d="M0 0 L10 5 L0 10 z" />
      </marker>
    </defs>

    <!-- zones -->
    <rect x="4" y="4" width="214" height="230" rx="4" style="fill: #f4f4f4" />
    <text class="lab" x="111" y="24" text-anchor="middle" style="fill: var(--ndp-grey)">CPU · ton programme C++</text>
    <rect x="240" y="4" width="516" height="230" rx="4" style="fill: var(--ndp-blue); opacity: .08" />
    <text class="lab" x="498" y="24" text-anchor="middle" style="fill: var(--ndp-blue)">GPU · la carte graphique</text>

    <!-- CPU -->
    <g class="st" :class="{ off: steps < 1 }">
      <rect class="box" x="20" y="50" width="182" height="54" rx="3" />
      <text class="t" x="111" y="73" text-anchor="middle">ofMesh</text>
      <text class="sub" x="111" y="91" text-anchor="middle">sommets, couleurs, indices</text>

      <rect class="box" x="20" y="130" width="182" height="72" rx="3" />
      <text class="t" x="111" y="153" text-anchor="middle">3 matrices</text>
      <text class="mono" x="111" y="171" text-anchor="middle">model · view</text>
      <text class="mono" x="111" y="187" text-anchor="middle">projection</text>
    </g>

    <!-- vertex shader -->
    <g class="st" :class="{ off: steps < 2 }">
      <path class="arr" d="M206 77 C230 77 236 110 254 110" marker-end="url(#gpu-head)" />
      <path class="arr" d="M206 166 C230 166 236 136 254 136" marker-end="url(#gpu-head)" />
      <text class="sub" x="111" y="222" text-anchor="middle">envoyées par setUniformMatrix4f</text>

      <rect class="box" x="260" y="80" width="170" height="86" rx="3" style="stroke: var(--ndp-orange); stroke-width: 2" />
      <text class="t" x="345" y="104" text-anchor="middle">vertex shader</text>
      <text class="sub" x="345" y="121" text-anchor="middle">une fois par sommet</text>
      <text class="mono" x="345" y="146" text-anchor="middle" style="font-size: 9.5px">gl_Position = P·V·M·pos</text>
    </g>

    <!-- automatique -->
    <g class="st" :class="{ off: steps < 3 }">
      <path class="arr" d="M434 123 H454" marker-end="url(#gpu-head)" />
      <rect x="460" y="80" width="130" height="86" rx="3" style="fill: #fff; stroke: var(--ndp-grey); stroke-width: 1.2; stroke-dasharray: 4 4" />
      <text class="t" x="525" y="104" text-anchor="middle" style="font-size: 13px">automatique</text>
      <text class="sub" x="525" y="124" text-anchor="middle">÷ w</text>
      <text class="sub" x="525" y="139" text-anchor="middle">viewport</text>
      <text class="sub" x="525" y="154" text-anchor="middle">Z-buffer</text>
    </g>

    <!-- fragment shader -->
    <g class="st" :class="{ off: steps < 4 }">
      <path class="arr" d="M594 123 H614" marker-end="url(#gpu-head)" />
      <rect class="box" x="620" y="80" width="126" height="86" rx="3" style="stroke: var(--ndp-orange); stroke-width: 2" />
      <text class="t" x="683" y="104" text-anchor="middle" style="font-size: 13px">fragment shader</text>
      <text class="sub" x="683" y="121" text-anchor="middle">une fois par pixel</text>
      <text class="mono" x="683" y="146" text-anchor="middle" style="font-size: 9.5px">outputColor</text>

      <path class="arr" d="M683 170 V196" marker-end="url(#gpu-head)" />
      <text class="cap" x="683" y="222" text-anchor="middle">pixels</text>
    </g>

    <text class="cap" x="380" y="262" text-anchor="middle">Le C++ prépare et envoie. Le GPU calcule, sommet par sommet puis pixel par pixel.</text>
  </svg>
</template>
