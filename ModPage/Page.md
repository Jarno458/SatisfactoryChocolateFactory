<div class="chocolate-rain">

<style>
.chocolate-rain {
  position: relative;
  isolation: isolate;
}

.chocolate-rain .choco {
  position: absolute;
  inset: 0;
  overflow: hidden;
  pointer-events: none;
  z-index: 0;
}

.chocolate-rain > :not(.choco):not(style) {
  position: relative;
  z-index: 1;
}

.chocolate-rain .choco span {
  position: absolute;
  top: -10px;
  left: var(--x);
  width: var(--size);
  height: calc(var(--size) * 1.4);
  border-radius: 50% 50% 45% 45%;
  background: #6b321c;
  box-shadow: inset 1px 1px 2px #c7844b;
  opacity: 0.9;
  animation: chocolate-snow-fall var(--speed) linear var(--delay) infinite;
}

.chocolate-rain .choco span:nth-child(3n) {
  background: #a65c31;
}

@keyframes chocolate-snow-fall {
  from { top: -10px; transform: translateX(0); }
  to { top: calc(100% + 10px); transform: translateX(20px); }
}
</style>

<div class="choco" aria-hidden="true">
<span style="--x:5%;--size:4px;--speed:10s;--delay:-2s"></span>
<span style="--x:18%;--size:3px;--speed:14s;--delay:-7s"></span>
<span style="--x:32%;--size:5px;--speed:9s;--delay:-4s"></span>
<span style="--x:47%;--size:3px;--speed:12s;--delay:-9s"></span>
<span style="--x:62%;--size:4px;--speed:11s;--delay:-3s"></span>
<span style="--x:76%;--size:3px;--speed:15s;--delay:-8s"></span>
<span style="--x:90%;--size:5px;--speed:10s;--delay:-6s"></span>
<span style="--x:5%;--size:4px;--speed:10s;--delay:-2s"></span>
<span style="--x:14%;--size:3px;--speed:8s;--delay:-3s"></span>
<span style="--x:22%;--size:5px;--speed:15s;--delay:-6s"></span>
<span style="--x:88%;--size:3px;--speed:12s;--delay:-9s"></span>
<span style="--x:94%;--size:4px;--speed:8s;--delay:-1s"></span>
<span style="--x:12%;--size:3px;--speed:7s;--delay:-4s"></span>
<span style="--x:36%;--size:5px;--speed:18s;--delay:-8s"></span>
</div>

# Chocolate Factory

An extension to the FICSMAS content focusing on mid to end factories

Dive into the wonderful world of chocolate production with:.
* Over 20 new Recipes
* Over 18 New Parts
* Over 10 New Decorative Buildings
* 2 New Skins 
* 2 New Equipments
* New AWESOME Sink points track 
* Over 20 New things sold in the AWESOME Shop
* New Statue/Trinket

Features unique build challenges and many delicious recipes
The mod incorporates several original FICSMAS parts and gives your FICSMAS wonderstars a new purpose 

</div>


