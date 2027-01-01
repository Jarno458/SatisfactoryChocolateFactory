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
<span style="--x:5%;--size:8px;--speed:10s;--delay:-2s"></span>
<span style="--x:18%;--size:6px;--speed:14s;--delay:-7s"></span>
<span style="--x:32%;--size:10px;--speed:9s;--delay:-4s"></span>
<span style="--x:47%;--size:6px;--speed:12s;--delay:-9s"></span>
<span style="--x:62%;--size:8px;--speed:11s;--delay:-3s"></span>
<span style="--x:76%;--size:6px;--speed:15s;--delay:-8s"></span>
<span style="--x:90%;--size:10px;--speed:10s;--delay:-6s"></span>
<span style="--x:5%;--size:8px;--speed:10s;--delay:-2s"></span>
<span style="--x:14%;--size:6px;--speed:8s;--delay:-3s"></span>
<span style="--x:22%;--size:10px;--speed:15s;--delay:-6s"></span>
<span style="--x:88%;--size:6px;--speed:12s;--delay:-9s"></span>
<span style="--x:94%;--size:8px;--speed:8s;--delay:-1s"></span>
<span style="--x:12%;--size:6px;--speed:7s;--delay:-4s"></span>
<span style="--x:36%;--size:10px;--speed:18s;--delay:-8s"></span>
</div>

# The Chocolate Factory

![Logo](https://raw.githubusercontent.com/Jarno458/SatisfactoryChocolateFactory/main/ModPage/Images/Logo.png)
![Intro1](https://raw.githubusercontent.com/Jarno458/SatisfactoryChocolateFactory/main/ModPage/Images/1.png)
![Intro2](https://raw.githubusercontent.com/Jarno458/SatisfactoryChocolateFactory/main/ModPage/Images/2.png)
![Intro3](https://raw.githubusercontent.com/Jarno458/SatisfactoryChocolateFactory/main/ModPage/Images/3.png)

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

</div>