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
  box-shadow: inset 1px 1px 2px #4d240eea;
  opacity: 0.9;
  animation: chocolate-snow-fall var(--speed) linear var(--delay) infinite;
}

.chocolate-rain .choco span:nth-child(3n) {
  background: #542911;
}

@keyframes chocolate-snow-fall {
  from { top: -10px; transform: translateX(0); }
  to { top: calc(100% + 10px); transform: translateX(20px); }
}
</style>

<div class="choco" aria-hidden="true">
<span style="--x:5%;--size:18px;--speed:10s;--delay:-2s"></span>
<span style="--x:18%;--size:16px;--speed:14s;--delay:-7s"></span>
<span style="--x:32%;--size:20px;--speed:9s;--delay:-4s"></span>
<span style="--x:47%;--size:16px;--speed:12s;--delay:-9s"></span>
<span style="--x:62%;--size:18px;--speed:11s;--delay:-3s"></span>
<span style="--x:76%;--size:16px;--speed:15s;--delay:-8s"></span>
<span style="--x:90%;--size:20px;--speed:10s;--delay:-6s"></span>
<span style="--x:5%;--size:18px;--speed:10s;--delay:-2s"></span>
<span style="--x:14%;--size:16px;--speed:8s;--delay:-3s"></span>
<span style="--x:22%;--size:20px;--speed:15s;--delay:-6s"></span>
<span style="--x:88%;--size:16px;--speed:12s;--delay:-9s"></span>
<span style="--x:94%;--size:18px;--speed:8s;--delay:-1s"></span>
<span style="--x:12%;--size:16px;--speed:7s;--delay:-4s"></span>
<span style="--x:36%;--size:20px;--speed:18s;--delay:-8s"></span>
<span style="--x:6%;--size:18px;--speed:15s;--delay:-3s"></span>
<span style="--x:22%;--size:16px;--speed:2s;--delay:-6s"></span>
<span style="--x:51%;--size:20px;--speed:4s;--delay:-7s"></span>
<span style="--x:97%;--size:16px;--speed:22s;--delay:-5s"></span>
<span style="--x:14%;--size:18px;--speed:12s;--delay:-4s"></span>
<span style="--x:64%;--size:16px;--speed:13s;--delay:-10s"></span>
<span style="--x:45%;--size:20px;--speed:25s;--delay:-5s"></span>
<span style="--x:33%;--size:18px;--speed:8s;--delay:-3s"></span>
<span style="--x:28%;--size:16px;--speed:7s;--delay:-2s"></span>
<span style="--x:8%;--size:20px;--speed:16s;--delay:-1s"></span>
<span style="--x:77%;--size:16px;--speed:2s;--delay:-8s"></span>
<span style="--x:69%;--size:18px;--speed:18s;--delay:-7s"></span>
<span style="--x:51%;--size:16px;--speed:6s;--delay:-5s"></span>
<span style="--x:30%;--size:20px;--speed:9s;--delay:-9s"></span>
</div>

![Logo](https://raw.githubusercontent.com/Jarno458/SatisfactoryChocolateFactory/main/ModPage/Images/Logo.png)
![Intro1](https://raw.githubusercontent.com/Jarno458/SatisfactoryChocolateFactory/main/ModPage/Images/1.png)

### Detailed Description

The Chocolate Factory extends up the current FICSMAS content ingame, but unlike the tradiotional FICSMAS content this mod focuses on mod to late game factories using a wide variety of production buildings up to and including even a particle accelerator, It does not require anything from Tier 9 Hub Tier. 

A MAM tree is made available by picking up a single FICSMAS gift, the tree focuses on chocolate production, starting with some basic ingredients build around Bauxite, as the only type of almond milk we can get on MASSAGE-2(A-B)b is alumond milk. while you process the food items into higher tiers, you will also find usage of FICSMAS content from the original game, such as `FICSMAS Actual Snow`, `FICSMAS Tree Branch`, `Candy Cane` and even a use for your large stockpiles of `FICSMAS Wonder Star`'s.

Along with the MAM tree you will also unlock new decorative buildings, and the bottom of the tree you will unlock a new `AWESOME Sink` challenge, where you have to sink the 4 pieces of the `FICSMAS Chocolate Train` in the correct order to obtain legally distinct `Golden Tickets`, that you can use to buy FICSMAS goods in the `AWESOME Shop`, along the items available for purchase there are new decorative buildables, a new `Chocolate Locomotive Trinket` for you build gun and even the pinnacle of chocolate engineering as whole new `Chocolate Statue`


### Download and Installation

[Download and Installation instructions are on the Github](https://github.com/Jarno458/SatisfactoryChocolateFactory)

### Showcase Video

<iframe width="560" height="315"
  src="https://www.youtube.com/watch?v=IZrFMgpBi2E"
  title="The Chocolate Factory (Showcase)"
  allowfullscreen>
</iframe>

[![Watch the video](https://img.youtube.com/vi/IZrFMgpBi2E/hqdefault.jpg)](https://www.youtube.com/watch?v=IZrFMgpBi2E)

### Example Screenshots

<div style="display: grid; grid-template-columns: repeat(4, 1fr); gap: 8px;">

<a href="https://raw.githubusercontent.com/Jarno458/SatisfactoryChocolateFactory/main/ModPage/Images/Screenshot1.png" target="_blank" rel="noopener noreferrer">
  <img src="https://raw.githubusercontent.com/Jarno458/SatisfactoryChocolateFactory/main/ModPage/Images/Screenshot1.png" alt="Example 1" style="width: 100%;">
</a>

<a href="https://raw.githubusercontent.com/Jarno458/SatisfactoryChocolateFactory/main/ModPage/Images/Screenshot2.png" target="_blank" rel="noopener noreferrer">
  <img src="https://raw.githubusercontent.com/Jarno458/SatisfactoryChocolateFactory/main/ModPage/Images/Screenshot2.png" alt="Example 2" style="width: 100%;">
</a>

<a href="https://raw.githubusercontent.com/Jarno458/SatisfactoryChocolateFactory/main/ModPage/Images/Screenshot3.png" target="_blank" rel="noopener noreferrer">
  <img src="https://raw.githubusercontent.com/Jarno458/SatisfactoryChocolateFactory/main/ModPage/Images/Screenshot3.png" alt="Example 3" style="width: 100%;">
</a>

<a href="https://raw.githubusercontent.com/Jarno458/SatisfactoryChocolateFactory/main/ModPage/Images/Screenshot4.png" target="_blank" rel="noopener noreferrer">
  <img src="https://raw.githubusercontent.com/Jarno458/SatisfactoryChocolateFactory/main/ModPage/Images/Screenshot4.png" alt="Example 4" style="width: 100%;">
</a>

</div>

### Thank you

![Intro2](https://raw.githubusercontent.com/Jarno458/SatisfactoryChocolateFactory/main/ModPage/Images/2.png)
![Intro3](https://raw.githubusercontent.com/Jarno458/SatisfactoryChocolateFactory/main/ModPage/Images/3.png)

</div>