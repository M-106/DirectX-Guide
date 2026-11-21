<div align=center>
<img src="./res/dx12_ultimate_700x525.jpg" width=60%></img>
</div>

# DirectX-Guide

This repo documents my learn-path and gained knowledges about learning DirectX (11 &amp; 12) with C++.

<br>

Contents:
- [Motivation](#motivation)
- [Installation](#installation)
- [Setup Installation (Developement)](#setup-installation-developement)
- [Learning Ressources](#learning-ressources)
- [CMake](./docs/cmake.md)
- [Visual Studio](./docs/visual_studio.md)
- [Rendering](./docs/rendering.md)
- [DirectX Learnings](./docs/driectx.md)
<!--FIXME: Audio, Game Input and the Toolkit also! -->
    

<br><br>

---
### Motivation

<!--
I love creating games, inspired by games like Need for Speed Rivals, TES: Skyrim, Dragon Age Inquisition, Outer Wilds, Clair Obscure: Expedition 33, and Dying Light 1. Creating games are the master class of Software Developement and the ebst part: the purpose is pure fun, digging into a gameplay system, understanding a game and trying to beat it...and games can be so different. Racing games, shooter, online-koop, survival games, story games and so on.

But my most inner fire of inspiration burns for the core of creating games. I always found it so stunning what some people are able to program, the core rendering engine, or other engine parts. Of course only the work on top of these parts make a game a good game, the lore, the world building, the landscape, the placement int the world, the cutscenes, and so on...but I never wanted to this kind of work...I wanted and still want to make the foundation on what this work are built on top, the game engine, the backend.

The backend is for me the real wonder of a game, creating a game, means creating a game engine for me and no spent second is a loose on the backend, while for me the frontend it feels not interesting...while I am well aware that it is also an art to do the frontend and need much talent, but I am to lazy and see not enough insparation for it.<br>
Most inspiriation I get from following games and the backend of them:
- Dying Light 1
- Dragon Age Inquisition (Frostbite Engine)  
- Doom
- Resident Evil 7
- TES: Skyrim

**My Way**

I can still remember very well the magic I felt and still feel when thinking and creating such software projects, the core of a novel digital world. I started with books like "Java will nur spielen: Programmieren lernen mit Spaß und Kreativität" to first learn Java, my first programming language. 
<div align=center><img src="res\motivation\java_will_nur_spielen.jpg" width=50%> </img></div>
Here my dream started with topics like game frameworks as Swing and JavaFX. I remember very well this one holiday week in autmn during halloween where we had the school project to make a game (I was in a Informatics class) and I was very new to programming and I tried to figure out how I can my own pokemon game, and ended up with a game where I only can walk tile-based...and that was it...but I learned so much during that project. I then continued to get better in java and eventually learned how to make a low budget bomberman game in Java and JavaFX and made a Pi Colission project where I could see a great progress. I saw more code, I learned from it and I also learned because of learning tasks. To that time a very simple book helped me a lot understanding how these systems work: "Java Game Programming: Ultimate Beginner's, Intermediate & Advanced Guide to Learn JAVA GAME Step-by-Step".
<div align=center><img src="res\motivation\java_game.jpg" width=50%> </img></div>
Next up I also tried to use an more advanced game engine framework with the book "Mastering LibGDX Game Development: Leverage the power of LibGDX to create a fully functional, customizable RPG game for your own commercial title", which truly inspires me until this day. <div align=center><img src="res\motivation\libgdx.png" width=50%> </img></div>
But my experience level was not high enough to understand the book and I was not able to solve problems I encounter on the setup of this book...to that time you was pretty lonely with your problems, no coding agent/LLM which nowadays helps you alot and can solve 99% of problems encountered in such books. Of course to that time there was online communities like Stack Overflow which was the first place to find help, as it is now LLMs.<br>
And later also the render framework OpenGL with the book "Warum sich der Dino furchtbar erschreckte: Lehrbuch zu Beleuchtung und Rendering mit Java, LWJGL, OpenGL, OpenCV und GLSL" got in view of my area of interest. It was a good point to make progress. From using frameworks which already making the rendering part for you, to understand how rendering works and how to use it by your own. But I never fully understood this book because of my experience level was too low for this book.
<div align=center><img src="res\motivation\Java_opengl.avif" width=50%> </img></div>
I also often learned with online courses from udemy to make a flappy bird game for example.<br>
Another book which I have still good in memory is "Design Patterns für die Spieleprogrammierung". It is from an awesome programmer who worked many years at EA (where EA used to be a talented company) and I loved this book...to that time I was still not super experienced so I had my difficulties with its abstract wording, but I really enjoyed the passion for making games and the knowledge of making games; still nowadays I can a lot more and undertsand this book much better.
<div align=center><img src="res\motivation\design_pattern.jpg" width=50%> </img></div>
I also tried books like "Game Programming in C++: Creating 3D Games: Creating 3D Games", which I was able to following along since my skill and knowledge enhanced and improved a lot over the years. <div align=center><img src="res\motivation\c++.png" width=50%> </img></div>. <br>
An important peak I reached when making my own game [Falling Champion](https://github.com/M-106/Falling-Champion), it was not my first game but it was the first time I was so inspired to make this game completly without any project from school, without getting an grade and I made it during the exams, where I should use my time to learn, but I was so happy to make my own game and so I also made a whole documentation over 30 pages, everything self written (to that time there were no LLMs) and even with UML diagrams. After that I eventually realized that making games is tiring and I was not sure in which direction I want to continue. What would be the next step? Do I want to use my learned skills in Java and C++ to make awesome 2D games, should I try to make 3D games, should I learn 3D game engines, and should I learn how to make music and sprites and other stuff by my own...so I got to an point where I had to ask myself how I continue and because it was only my own private projects: what I really want to do.<br>
In the next years I could not find a solution for myself and so I continued with my main study of deep learning and at the same time I gathered more and more experience in Python (which got my new comfort programming language) and C++ (which got my new favourite language) and got to know some knowledge about Unreal Engine Blueprints and C++...and I realized that I do not want to use and game engine or heavy framework...I want to build game engines by my own and my greatest inspirations did mainly build on top of DirectX, so my dream was since then to learn this render lib. You see that it took me many years and a big break in my private dream project in making games, to set how I want to continue...but consider that of course I always was busy...there is always much to do for my bachelor and master of deep learning and also in other parts of life...life never gets boring.<br>
But after setting up my new direction it also took me about a year to clearly set the focus...because I still was sometimes not sure if I should better learn Vulkan or Unreal Engine. But in the end I decided for DirectX and with the book "Intro to Game Programming Using DirectX 12" I had a really nice ressource which took me nicely on my hand and at the same time I would learn the tool which most of my idol games used...very exciting. And here we are...

<div align=center><img src="./res/3D_Game_Programming_Using_DirectX12_Frank_Luna_Cover.jpg" width=50%></img></div>

My history showed that I often tried to follow my dream and bought books and courses which often where ahead of my experience and so I often could not make much progress with them, but still I would claim that I learned a lot of every book of them. Interestingly since I got more experienced I lost my motivation due to the many possiblities and since I realiszed how difficult it is to make a own game if you make everything by your own and if you want to advance further more in the direction of the games you love (which use to have many 100 talented experts working for years to achieve such excellent games). I think what I learned from that is that you should not give up of your dreams. Sometimes you must adjust your dreams and change your expectations but it is important to follow your dreams, you maybe have to learn a lot and buy a lot of books but on some point you find the right ressource to the right time. The way to your dream is an improtant part of it and you come to the point where you have to decide where to go right now, but remeber that this is not forever, you can still change the path and direction on any point, just continue...sometimes there are struggles which are just an important part of the way to find the right path.


**The Way of Programming**

Another important and very difficult topic is AI/LLMs. Of course programmers are lazy and so you use the tools which are available, to my time that was Stackoverflow, Course and books. I read code, read explanation, sometimes also took just the code and often have to adjust it to my problem. But still I alwys had to think about the core structure by my own and many problems I found no solution in the interent and even if I found, it was sometimes very hard to fix them.<br>
With the rise of Large Language Models and the ability of just asking for personlized help from an expert in about every field...it is so much easier and comfortable to fix problems of setups and of course general algorithmic questions.
That even got much much bigger because nowadays you have code agents which read and write directly and all your files ad are able to understand a whole complex project in seconds...I probably could do all my game projects in the past for which I needed computed together maybe half of a year or something, in one day and the result maybe would be much much better. On my current working job as machine elarning engineer I do not program by myself anymore...the company wants me to use Claude Code to be more efficient and the result is most likely also better. So that brings to the question...why should anyone code anymore.
I will be honest...I miss the days of struggling alone without an LLM help on my side...it was much harder to write line by line...reading others code and trying to figure out how this can be used in the current project. It was much slower pasted...and I am convinced that my code was not better readable, maintable or in general better than of the current coding agents...but it was my code. It is what I learned, what I studied for many years, and what seems nowadays like an dying art...because it is hard to make and need much time, coming with design pattern and architectural thoughts, which all seem to be not important anymore. My teacher used to say (in 2025) that programmers does not need to write code anymore...they just have to read code much more and checking for errors and giving good prompts to guide the LLM, but I currently see that this is not true anymore. Programmers will also forget how to read code, because LLMs are so good in writing code, that it is often misguiding to give architectural cosntraints and writting tests or letting tests generate is a more efficient method, because if I generate more than 10000 lines in a few minutes, how have the time and patience to read so much code...<br>
So programming is hard but nowadays everybody can create complex software which even really works well and performs well and is secure if tested correctly.
For me that is of course very sad. I love programming but I can not comptete with the speed and knowledge distillation ability of LLMs. Of course that makes my work much easier but also much less interesting...I love programming.
So my point is that for my private dream of making games and this project here of learning DirectX, I decided to use LLMs only for guidance or help but I will not copy and paste a single line and code agents are forbidden. A game engine written by only AI is not my game engine. With this project I have the possibility to still can continue the old slow programmming, continue learning how to better code, learn new libs, learn new pattern. In that way I still can do what I really learned what I really wanted to do. And yes it will be much much slower and the result might still be worse, but it will be my product and I will have learned much about it and I had fun during it and I keep "programming" alive, stopping brain rotting and stopping forgetting my inner passion. 
To summarize, I think it is good to use modern tools and it is the normal way, but it need the right balance and if not only the result matters but also the way of to product then it might be good to using an much more ineeffcient way if you can have more fun and a much bigger learn effect from it. Programming should not be forget and is an art which wants to be learned and practised a life long. Sometimes the hard way is the better way. Still not feel bad if you are stuck and need to use such tools to continue.

-->


I love creating games, inspired by games like Need for Speed Rivals, TES: Skyrim, Dragon Age: Inquisition, Outer Wilds, Clair Obscur: Expedition 33, and Dying Light 1. Creating games is the master class of software development, and the best part is that the purpose is pure fun: digging into a gameplay system, understanding a game, and trying to beat it. Games can also be so different, ranging from racing games, shooters, and online co-op to survival games, story games, and so on.

But my deepest fire of inspiration burns for the core of creating games. I have always found it stunning what some people are able to program, like the core rendering engine or other engine parts. Of course, it is the work on top of these parts that makes a game a good game, such as the lore, the world-building, the landscape, the object placement in the world, the cutscenes, and so on. However, I never wanted to do that kind of work. I wanted, and still want, to build the foundation on which this work rests: the game engine, the backend.

For me, the backend is the real wonder of a game. Creating a game means creating a game engine, and no second spent on the backend is wasted. Meanwhile, the frontend does not feel interesting to me. I am well aware that doing the frontend is also an art that requires a lot of talent, but I am too lazy for it and simply do not feel enough inspiration there.<br>
Most of my inspiration comes from the following games and their backends:
- Dying Light 1
- Dragon Age: Inquisition (Frostbite Engine)  
- Doom
- Resident Evil 7
- TES: Skyrim

**My Way**

I can still remember very well the magic I felt, and still feel, when thinking about and creating such software projects, the core of a novel digital world. I started with books like "Java will nur spielen: Programmieren lernen mit Spaß und Kreativität" to learn Java, my first programming language. 

<!-- <div align="center">
  <img src="res/motivation/java_will_nur_spielen.jpg" width="30%" style="border-radius: 16px; border: 1px solid rgba(255, 255, 255, 0.18); box-shadow: 0 12px 30px rgba(0, 0, 0, 0.25);">
</div> -->

<br><br>

<div align="center">
  <img 
    src="res/motivation/java_will_nur_spielen.jpg" 
    width="30%" 
    style="
      padding: 6px;
      border-radius: 24px;
      background: rgba(255, 255, 255, 0.08);
      backdrop-filter: blur(12px);
      -webkit-backdrop-filter: blur(12px);
      border: 1px solid rgba(255, 255, 255, 0.28);
      box-shadow: 
        inset 0 1px 1px rgba(255, 255, 255, 0.4),
        0 24px 48px -12px rgba(0, 0, 0, 0.45);
    "
  >
</div>

<br><br>

<!--
<div align=center><img src="res\motivation\java_will_nur_spielen.jpg" width=30%> </img></div>

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="res/motivation/java_will_nur_spielen-dark.png">
  <source media="(prefers-color-scheme: light)" srcset="res/motivation/java_will_nur_spielen-light.png">
  <img alt="Java will nur spielen book cover" src="res/motivation/java_will_nur_spielen-light.png" width="30%">
</picture>
-->

Here my dream started with topics like game frameworks such as Swing and JavaFX. I remember very well this one holiday week in autumn during Halloween when we had a school project to make a game (I was in an informatics class). I was very new to programming and tried to figure out how I could make my own Pokémon game. I ended up with a game where you could only walk around on a tile grid, and that was it, but I learned so much during that project. I then continued to get better at Java and eventually learned how to make a low-budget Bomberman game in Java and JavaFX, as well as a Pi Collision project where I could see great progress. I saw more code, I learned from it, and I also learned through practice tasks. At that time, a very simple book helped me a lot in understanding how these systems work: "Java Game Programming: Ultimate Beginner's, Intermediate & Advanced Guide to Learn JAVA GAME Step-by-Step".

<!-- <div align="center">
  <img src="res/motivation/java_game.jpg" width="30%" style="border-radius: 16px; border: 1px solid rgba(255, 255, 255, 0.18); box-shadow: 0 12px 30px rgba(0, 0, 0, 0.25);">
</div> -->

<br><br>

<div align="center">
  <img 
    src="res/motivation/java_game.jpg" 
    width="30%" 
    style="
      padding: 6px;
      border-radius: 24px;
      background: rgba(255, 255, 255, 0.08);
      backdrop-filter: blur(12px);
      -webkit-backdrop-filter: blur(12px);
      border: 1px solid rgba(255, 255, 255, 0.28);
      box-shadow: 
        inset 0 1px 1px rgba(255, 255, 255, 0.4),
        0 24px 48px -12px rgba(0, 0, 0, 0.45);
    "
  >
</div>

<br><br>

Next up, I also tried to use a more advanced game engine framework with the book "Mastering LibGDX Game Development: Leverage the power of LibGDX to create a fully functional, customizable RPG game for your own commercial title", which truly inspires me to this day. 

<!-- <div align="center">
  <img src="res/motivation/libgdx.png" width="30%" style="border-radius: 16px; border: 1px solid rgba(255, 255, 255, 0.18); box-shadow: 0 12px 30px rgba(0, 0, 0, 0.25);">
</div> -->

<br><br>

<div align="center">
  <img 
    src="res/motivation/libgdx.png" 
    width="30%" 
    style="
      padding: 6px;
      border-radius: 24px;
      background: rgba(255, 255, 255, 0.08);
      backdrop-filter: blur(12px);
      -webkit-backdrop-filter: blur(12px);
      border: 1px solid rgba(255, 255, 255, 0.28);
      box-shadow: 
        inset 0 1px 1px rgba(255, 255, 255, 0.4),
        0 24px 48px -12px rgba(0, 0, 0, 0.45);
    "
  >
</div>

<br><br>

But my experience level was not high enough to understand the book, and I was not able to solve the problems I encountered during the setup. At that time, you were pretty lonely with your problems. There was no coding agent or LLM, which nowadays helps you a lot and can solve 99% of the problems encountered in such books. Of course, back then there were online communities like Stack Overflow, which was the first place to find help, just as LLMs are now.<br>
Later, the rendering framework OpenGL also caught my interest with the book "Warum sich der Dino furchtbar erschreckte: Lehrbuch zu Beleuchtung und Rendering mit Java, LWJGL, OpenGL, OpenCV und GLSL". It was a good step to make progress, moving from using frameworks that already handle the rendering part for you to understanding how rendering works and how to do it on your own. Still, I never fully understood this book because my experience level was too low for it.

<!-- <div align="center">
  <img src="res/motivation/Java_opengl.avif" width="30%" style="border-radius: 16px; border: 1px solid rgba(255, 255, 255, 0.18); box-shadow: 0 12px 30px rgba(0, 0, 0, 0.25);">
</div> -->

<br><br>

<div align="center">
  <img 
    src="res/motivation/Java_opengl.avif" 
    width="30%" 
    style="
      padding: 6px;
      border-radius: 24px;
      background: rgba(255, 255, 255, 0.08);
      backdrop-filter: blur(12px);
      -webkit-backdrop-filter: blur(12px);
      border: 1px solid rgba(255, 255, 255, 0.28);
      box-shadow: 
        inset 0 1px 1px rgba(255, 255, 255, 0.4),
        0 24px 48px -12px rgba(0, 0, 0, 0.45);
    "
  >
</div>

<br><br>

I also often learned with online courses from Udemy, for example to make a Flappy Bird game.<br>
Another book which I still have good memories of is "Design Patterns für die Spieleprogrammierung". It is from an awesome programmer who worked for many years at EA (back when EA used to be a talented company), and I loved this book. At that time I was still not super experienced, so I had my difficulties with its abstract wording, but I really enjoyed the passion and knowledge of making games. Nowadays, I know a lot more and understand this book much better.

<!-- <div align="center">
  <img src="res/motivation/design_pattern.jpg" width="30%" style="border-radius: 16px; border: 1px solid rgba(255, 255, 255, 0.18); box-shadow: 0 12px 30px rgba(0, 0, 0, 0.25);">
</div> -->

<br><br>

<div align="center">
  <img 
    src="res/motivation/design_pattern.jpg" 
    width="30%" 
    style="
      padding: 6px;
      border-radius: 24px;
      background: rgba(255, 255, 255, 0.08);
      backdrop-filter: blur(12px);
      -webkit-backdrop-filter: blur(12px);
      border: 1px solid rgba(255, 255, 255, 0.28);
      box-shadow: 
        inset 0 1px 1px rgba(255, 255, 255, 0.4),
        0 24px 48px -12px rgba(0, 0, 0, 0.45);
    "
  >
</div>

<br><br>

I also tried books like "Game Programming in C++: Creating 3D Games", which I was able to follow along with since my skills and knowledge had enhanced and improved a lot over the years. 

<!-- <div align="center">
  <img src="res/motivation/c++.png" width="30%" style="border-radius: 16px; border: 1px solid rgba(255, 255, 255, 0.18); box-shadow: 0 12px 30px rgba(0, 0, 0, 0.25);">
</div> -->

<br><br>

<div align="center">
  <img 
    src="res/motivation/c++.png" 
    width="30%" 
    style="
      padding: 6px;
      border-radius: 24px;
      background: rgba(255, 255, 255, 0.08);
      backdrop-filter: blur(12px);
      -webkit-backdrop-filter: blur(12px);
      border: 1px solid rgba(255, 255, 255, 0.28);
      box-shadow: 
        inset 0 1px 1px rgba(255, 255, 255, 0.4),
        0 24px 48px -12px rgba(0, 0, 0, 0.45);
    "
  >
</div>

<br><br>

I reached an important peak when making my own game, [Falling Champion](https://github.com/M-106/Falling-Champion). It was not my first game, but it was the first time I was so inspired to make a game completely without any school project or grade. I even made it during my exams, when I should have been using my time to study, because I was so happy to make my own game. I also wrote a whole documentation of over 30 pages completely by myself (at that time there were no LLMs), even including UML diagrams. After that, I eventually realized that making games is tiring, and I was not sure in which direction I wanted to continue. What would be the next step? Did I want to use my skills in Java and C++ to make awesome 2D games, should I try to make 3D games, should I learn 3D game engines, or should I learn how to make music, sprites, and other assets on my own? I got to a point where I had to ask myself how to continue and, because these were only my own private projects, what I really wanted to do.<br>
In the following years, I could not find a solution for myself, so I continued with my main studies in deep learning. At the same time, I gathered more and more experience in Python (which became my new comfort programming language) and C++ (which became my new favorite language), and I also gained some knowledge about Unreal Engine Blueprints and C++. Through this, I realized that I do not want to use a game engine or a heavy framework. I want to build game engines on my own. Since my greatest inspirations were mainly built on top of DirectX, my dream since then has been to learn this rendering library. You can see that it took me many years and a big break in my private dream of making games to figure out how I wanted to continue. Of course, I was always busy, as there was always much to do for my bachelor's and master's degrees in deep learning and in other parts of life. Life never gets boring.<br>
Even after setting my new direction, it took me about a year to clearly set the focus, because I was still sometimes not sure if I should learn Vulkan or Unreal Engine instead. In the end, I decided on DirectX. With the book "Introduction to 3D Game Programming with DirectX 12", I found a really nice resource that guided me step by step, and at the same time I would learn the tool that most of my idol games used. Very exciting. And here we are...

<!-- <div align="center">
  <img src="./res/3D_Game_Programming_Using_DirectX12_Frank_Luna_Cover.jpg" width="30%" style="border-radius: 16px; border: 1px solid rgba(255, 255, 255, 0.18); box-shadow: 0 12px 30px rgba(0, 0, 0, 0.25);">
</div> -->

<br><br>

<div align="center">
  <img 
    src="./res/3D_Game_Programming_Using_DirectX12_Frank_Luna_Cover.jpg" 
    width="30%" 
    style="
      padding: 6px;
      border-radius: 24px;
      background: rgba(255, 255, 255, 0.08);
      backdrop-filter: blur(12px);
      -webkit-backdrop-filter: blur(12px);
      border: 1px solid rgba(255, 255, 255, 0.28);
      box-shadow: 
        inset 0 1px 1px rgba(255, 255, 255, 0.4),
        0 24px 48px -12px rgba(0, 0, 0, 0.45);
    "
  >
</div>

<br><br>

My history shows that I often tried to follow my dream and bought books and courses that were ahead of my experience, so I often could not make much progress with them. Still, I would claim that I learned a lot from every single one of them. Interestingly, as I got more experienced, I lost my motivation due to the many possibilities and because I realized how difficult it is to make your own game if you do everything yourself, especially if you want to move closer to the games you love (which usually have hundreds of talented experts working for years to achieve such excellent results). I think what I learned from that is that you should not give up on your dreams. Sometimes you must adjust your dreams and change your expectations, but it is important to follow them. You might have to learn a lot and buy a lot of books, but at some point you find the right resource at the right time. The way to your dream is an important part of it. You will come to a point where you have to decide where to go right now, but remember that this is not forever. You can still change your path and direction at any point. Just continue, because sometimes the struggles are simply an important part of finding the right path.


**The Way of Programming**

Another important and very difficult topic is AI and LLMs. Of course, programmers are lazy, so you use the tools that are available. In my time, that was Stack Overflow, courses, and books. I read code, read explanations, and sometimes just took a snippet and adjusted it to my problem. Still, I always had to figure out the core structure on my own. For many problems, there was no clear answer on the internet, and even when there was, fixing it was often a real grind.

With the rise of Large Language Models and the ability to ask for personalized help from an expert in almost every field, it became much easier to fix setup issues and work through algorithmic questions.
That got even bigger with coding agents that read and write directly across all your files and understand a whole complex project in seconds. I could probably recreate all my past game projects, which took me maybe half a year combined, in a single day, and the result might even be much better. At my current job as a machine learning engineer, I barely program by myself anymore. My company wants me to use Claude Code to be more efficient, and the result is most likely better too. So that brings up a real question: why should anyone write code anymore?

I will be honest, I miss struggling alone without LLM help on my side. Writing everything line by line, reading other people's code, and figuring out how to adapt it to my project was much harder and much slower-paced. I am convinced my code was not more readable, maintainable, or generally better than what current coding agents produce, yet it was my code. It is what I studied for years, and nowadays it feels like a dying art, because thinking through design patterns and architecture takes time and effort that often seems ignored. My teacher used to say in 2025 that programmers do not need to write code anymore, they just have to read code more, check for errors, and write good prompts to guide the LLM. However, I already see that even this is shifting. People also risk forgetting how to read code properly when LLMs write so fast that micromanaging architecture feels slow, and generating tests or letting tests check output scales better than reading ten thousand lines of generated code in a few minutes.

At the same time, there is a real hidden cost when we skip the struggle. If you never debug a broken setup or trace a tricky memory bug yourself, you lose the mental map of how systems actually fail in production, and when an AI agent introduces a subtle edge-case bug deep inside a large codebase, spotting what went wrong becomes much harder. Programming is hard, yet nowadays almost anyone can build complex software that works well, performs well, and stays secure if tested properly.

For me, that is honestly sad. I love programming, and I cannot compete with the speed and knowledge distillation of LLMs. That makes my daily work easier, but also less interesting, because I genuinely enjoy the act of programming.
So for my private dream of making games and this project of learning DirectX, I decided to use LLMs only for guidance or explanations, with zero copy-pasting and coding agents strictly forbidden. A game engine written mostly by AI is not my game engine. This project gives me a way to keep the slow way of programming alive, to keep learning how to write cleaner code, pick up new libraries, and practice patterns. Yes, it will be much slower and the result might still be worse, but it will be my product. I will learn a lot from it, have fun doing it, and keep programming alive in my own head instead of letting my skills and passion fade.

To summarize, using modern tools makes sense and is the normal way forward, but it needs the right balance. When the journey matters just as much as the final product, taking a slower, less efficient path is worth it if it gives you more fun and deeper learning. Programming is an art meant to be learned and practiced for a lifetime, and sometimes the hard way is the better way. Still, do not feel bad if you get stuck and need to use these tools to keep moving.

In the end, use the tools you have fun with, enjoy what you build, and make what inspires you. What inspires me is reading about programming and programming by myself.

<!-- Another important and very difficult topic is AI and LLMs. Of course, programmers are lazy, so you use the tools that are available. In my time, that was Stack Overflow, courses, and books. I read code, read explanations, and sometimes just took the code and adjusted it to my problem. Still, I always had to think about the core structure on my own. For many problems, I found no solution on the internet, and even if I did, it was sometimes very hard to fix them.<br>
With the rise of Large Language Models and the ability to just ask for personalized help from an expert in almost every field, it is so much easier and more comfortable to fix setup problems and general algorithmic questions.
That has become even bigger because nowadays you have coding agents that read and write directly across all your files and are able to understand a whole complex project in seconds. I could probably do all my past game projects, which together took me maybe half a year, in one day, and the result might even be much, much better. At my current job as a machine learning engineer, I do not program by myself anymore. The company wants me to use Claude Code to be more efficient, and the result is most likely better too. So that brings up the question: why should anyone code anymore?
I will be honest, I miss the days of struggling alone without an LLM helping on my side. It was much harder to write line by line, reading others' code and trying to figure out how it could be used in the current project. It was much slower-paced, and I am convinced that my code was not more readable, maintainable, or generally better than that of current coding agents, but it was my code. It is what I learned, what I studied for many years, and what nowadays feels like a dying art, because it is hard to do and takes a lot of time to come up with design patterns and architectural thoughts, which all seem to be unimportant now. My teacher used to say (in 2025) that programmers do not need to write code anymore, that they just have to read code much more, check for errors, and give good prompts to guide the LLM. However, I currently see that even this is not true anymore. Programmers will also forget how to read code, because LLMs are so good at writing code that it is often counterproductive to give strict architectural constraints. Writing tests, or letting tests be generated, is a more efficient method, because if I generate more than 10,000 lines in a few minutes, who has the time and patience to read so much code?<br>
Programming is hard, yet nowadays everybody can create complex software that works well, performs well, and is secure if tested properly.
For me, that is of course very sad. I love programming, but I cannot compete with the speed and knowledge distillation ability of LLMs. Of course, that makes my work much easier, but also much less interesting, because I love programming.
So my point is that for my private dream of making games and this project of learning DirectX, I decided to use LLMs only for guidance or help, but I will not copy and paste a single line, and coding agents are forbidden. A game engine written only by AI is not my game engine. With this project, I have the possibility to continue the old, slow way of programming, to continue learning how to write better code, learn new libraries, and learn new patterns. In that way, I can still do what I really learned and what I really wanted to do. Yes, it will be much, much slower, and the result might still be worse, but it will be my product. I will have learned a lot from it, I will have had fun during it, and I will keep "programming" alive, stopping brain rot and making sure I do not forget my inner passion. 
To summarize, I think it is good to use modern tools, and it is the normal way forward, but it needs the right balance. If not only the result matters, but also the journey to the product, then it might be good to use a much more inefficient way if you can have more fun and a much bigger learning effect from it. Programming should not be forgotten, as it is an art that wants to be learned and practiced for a lifetime. Sometimes the hard way is the better way. Still, do not feel bad if you are stuck and need to use such tools to continue.

In the end use the tools you have fun with and just have fun and make what inspries yourself. Me inspires to read about programming and program by myself. -->



<br><br>

---
### Installation

> A Windows OS is required for DirectX developement!

The DirectX framework should be already installed with every windows update.<br>
To check your DirectX drivers just type `dxdiag` into your search bar in windows (or you type it in: `WIN + R`) and hit enter, this will open a window where you can see your driver and which checks your installation. <br>
Explicit downloading is possible via [DirectX End-User Runtime Web Installer](https://www.microsoft.com/en-us/download/details.aspx).

Reference:
- https://support.microsoft.com/en-us/topic/how-to-install-the-latest-version-of-directx-d1f5ffa5-dae2-246c-91b1-ee1e973ed8c2

<br>

You also will need [Git](https://git-scm.com/install/windows), maybe [CMake](https://cmake.org/download/), maybe [Visual Studio](https://visualstudio.microsoft.com/de/) or a C++ Compiler (Clang/G++) which can be all (also CMake) get installed via [MSYS2](https://www.msys2.org/) which is recommend if you do not want to use Visual Studio.<br>

> Notice: Visual Studio do provide good Debugging tools.

> In Visual Studio make sure to click following during the installation:
> - Desktop development with C++ (workload) 
> - Gamedevelopment with C++ (workload)
> - C++-Cmake-tools for Windows (single component) → most likely already marked from one of the once before


<br><br>

---
### Setup

shows different setup solutions, msys, vs, ?

<br>

#### Visual Studio

1. [Download Visual Studio here](https://visualstudio.microsoft.com/de/downloads/).
2. Run the installation process and make sure to install C++ and Gamedevelopement tools.
3. Also create a `src` folder
4. Next create a new project and choose "CMake Project" as base project and set the created src folder as folder and a wished name (do not place the project configure file and the project files in the same folder -> do  not check the checkbox).<br>Also add a src and a include directory and add there the `.cpp` and the `.h` (see below). <br>I get now a structure like this:
    ```text
    DirectX-Guide
    ----| README.md
    ----| src
    ---------| DirectX-Learning
    --------------| out
    --------------| CMakeLists.txt
    --------------| CMakePresets.json
    --------------| 01-Basics
    -------------------| CMakeLists.txt
    -------------------| src
    -----------------------| 01-Basics.cpp
    -------------------| include
    -----------------------| 01-Basics.h
    ```
    > The top-level of this guide can't be seen in the VS project. The `DirectX-Learning` is the top-level dir in the VS project.
5. Now change the global CMakeLists.txt (my project name was `DirectX-Guide`):
    ```cmake
    # Set CMake Version and general project settings
    cmake_minimum_required (VERSION 3.26)
    project ("DirectX-Guide" LANGUAGES CXX)

    # Activate Hot Reload for MSVC-Compiler
    if (POLICY CMP0141)
        cmake_policy(SET CMP0141 NEW)
        set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
    endif()

    # Set Cmake verison
    set(CMAKE_CXX_STANDARD 20)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)

    # Add external libs
    include(cmake/FetchDependencies.cmake)

    # Run/add subproject CMake
    add_subdirectory ("01_Basics")
    ```
6. Change now the sub CMakeLists.txt:
    ```cmake
    # Add executables (.cpp/.h)
    #    => maybe remove and add every file
    #       seperatly, then missing files will not happen (probably)
    #       and changes in the code/cmake run will be better visible
    file(GLOB_RECURSE ENGINE_SOURCES CONFIGURE_DEPENDS 
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
    )

    file(GLOB_RECURSE ENGINE_HEADERS CONFIGURE_DEPENDS 
        "${CMAKE_CURRENT_SOURCE_DIR}/include/*.h"
    )

    add_executable(DirectXGuide
        01_Basics.cpp
        ${ENGINE_SOURCES}
        # ${ENGINE_HEADERS}
    )

    target_compile_features(DirectXGuide PRIVATE cxx_std_20)

    target_include_directories(DirectXGuide PRIVATE 
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
    )


    # link external libs
    target_link_libraries(DirectXGuide PRIVATE 
        DirectXTK12
        dxc  # manually added/downloaded
        d3d12  # from windows sdk
        dxgi  # from windows sdk
        dxguid  # from windows sdk
        imgui
    )
    ```
7. Right-Click on the top project folder and add new folder and type `Scripts` or `cmake` + right-click on this new folder and add new file which you name as `FetchLibraries.cmake`
8. Inside of the new created `FetchLibraries.cmake` file:
    ```cmake
    include(FetchContent)
    set(EXTERNAL_DIR ${CMAKE_SOURCE_DIR}/external)


    # DirectX Toolkit
    FetchContent_Declare(
    DirectXTK12
    GIT_REPOSITORY https://github.com/microsoft/DirectXTK12.git
    GIT_TAG may2026
    )

    FetchContent_MakeAvailable(DirectXTK12)



    # DirectX Shader Compiler
    add_library(dxc SHARED IMPORTED)

    set_target_properties(dxc PROPERTIES
        IMPORTED_CONFIGURATIONS "RELEASE;DEBUG"

        IMPORTED_IMPLIB_RELEASE
            "${EXTERNAL_DIR}/dxc/lib/x64/dxcompiler.lib"
        IMPORTED_LOCATION_RELEASE
            "${EXTERNAL_DIR}/dxc/bin/x64/dxcompiler.dll"

        # fallback: use same files for Debug if you don't have debug build
        IMPORTED_IMPLIB_DEBUG
            "${EXTERNAL_DIR}/dxc/lib/x64/dxcompiler.lib"
        IMPORTED_LOCATION_DEBUG
            "${EXTERNAL_DIR}/dxc/bin/x64/dxcompiler.dll"
    )

    target_include_directories(dxc INTERFACE
        "${EXTERNAL_DIR}/dxc/inc"
    )



    # ImGUI

    # manually do: 
    # cd F:/src/DirectX-Guide/src/DirectX-Learning
    # mkdir external
    # git submodule add https://github.com/ocornut/imgui.git
    add_library(imgui
        ${EXTERNAL_DIR}/imgui/imgui.cpp
        ${EXTERNAL_DIR}/imgui/imgui_draw.cpp
        ${EXTERNAL_DIR}/imgui/imgui_tables.cpp
        ${EXTERNAL_DIR}/imgui/imgui_widgets.cpp
        ${EXTERNAL_DIR}/imgui/backends/imgui_impl_dx12.cpp
        ${EXTERNAL_DIR}/imgui/backends/imgui_impl_win32.cpp
    )

    target_include_directories(imgui PUBLIC
        ${EXTERNAL_DIR}/imgui
        ${EXTERNAL_DIR}/imgui/backends
    )

    target_link_libraries(imgui PUBLIC
        d3d12
        dxgi
        dxguid
    )

    target_compile_definitions(imgui PUBLIC
        IMGUI_IMPL_WIN32
        IMGUI_IMPL_DX12
    )
    ```
    Which will fetch external libs during building.
9. I also added the original code via:
    ```git
    cd F:/src/DirectX-Guide/src
    git submodule update --init --recursive
    git submodule add https://github.com/d3dcoder/d3d12book_2ed.git
    ```
10. Next make sure to install the **Windows SDK** by downloading the installer (and run it) under: https://learn.microsoft.com/de-de/windows/apps/windows-sdk/downloads
11. One of the external libs used is the ImGUI which you have to clone:
    ```bash
    cd F:/src/DirectX-Guide/src/DirectX_Learning
    mkdir external
    cd external
    git submodule init
    git submodule add https://github.com/ocornut/imgui.git
    ```
12. Another external lib needed is the DirectX Shader Compiler which you should download precompiled from [GitHub](https://github.com/microsoft/DirectXShaderCompiler/releases?utm_source=chatgpt.com).<br>Just download a dxc zip file and unzip it under `cd your_repo/src/DirectX_Learning/extrnal/dxc`.<br>
This should contain files like:
    ```text
    /bin/x64/dxcompiler.dll
    /bin/x64/dxil.dll
    /lib/x64/dxcompiler.lib
    /include/dxcapi.h
    ```

> Also see the external libs part [here](./docs/visual_studio.md#add-external-libs).

<br>

Workflow:
1. Generate files for compilation: `Project` → `Delete Cache and Reconfigure`
2. Compile your code:<br>
    `Build`/`Erstellen` → `Build all new`
3. Run your code by clicking the green run button


<!--
<br><br>

Alternativly you can compile and run your code independent from VS via MSYS2.

Run CMake manually in MSYS2 / terminal

This is the “classic CMake workflow”.

1. open MSYS2 shell (MSYS2 MinGW 64-bit shell)
2. go to project root
    ```bash
    cd /f/src/DirectX-Guide/src/DirectX_Learning
    ```
3. create build folder
    ```bash
    # if already existing, clean dir
    rm -r build
    
    mkdir build
    cd build
    ```
4. configure CMake<br>
    If using Visual Studio compiler (MSVC):
    ```bahs
    cmake .. -G "Visual Studio 17 2022" -A x64
    ```
    OR Ninja (faster, recommended):
    ```bash
    cmake .. -G Ninja
    ```
5. build project
    MSVC generator:
    ```bash
    cmake --build . --config Debug
    ```
    Ninja:
    ```bash
    cmake --build .
    ```
6. run executable<br>
    `./Debug/DirectXGuide.exe`<br>
    <br>
    (or ./DirectXGuide.exe depending on generator)
-->


<br><br>

> Alternativly you can use GCC via MSYS or another other compiler. 



<br><br>

---
### Learning Ressources

I can highly recommend the book from Frank Luna and most of the Online Guides (see below). Also some of the Udemy and YouTube courses are very helpful.

- Books:
    - `Intro to Game Programming Using DirectX 12` Second Edition (ISBN: 978-1-68392-916-1) by Frank Luna is somewhat the bible of DirectX and is recommended from many. There is also the First Edition and the same book for DirectX 11 but the code could be deprecated so the newest second edition from 2025 is recommended. [[Amazon Link]](https://www.amazon.de/Intro-Game-Programming-Using-DirectX/dp/1683929160/ref=pd_lpo_d_sccl_1/259-8087391-5088825) [[Thalia Link]](https://www.thalia.de/shop/home/artikeldetails/A1069273797)
    <div align=center><img src="./res/3D_Game_Programming_Using_DirectX12_Frank_Luna_Cover.jpg" width=40%></img></div>

    - `DirectX Compute: High-Performance Compute Programming with DirectX and Compute Shaders` (ISBN: 979-8278114772) by  Kenwright → be warned that this is probably an AI book but maybe can still provide some useful information. Only as side-quest book ok-ish. [[Amazon Link]](https://www.amazon.de/DirectX-Compute-High-Performance-Programming-Shaders/dp/B0G64LD78S/ref=sr_1_1)
    - `DirectX+HLSL/Graphics/Compute All-in-One` (ISBN: 979-8289659729) by  Kenwright with the same warning as before as it is the same author. Only as side-quest book ok-ish. [[Amazon Link]](https://www.amazon.de/DirectX-HLSL-Graphics-Compute-All/dp/B0FFMXPSFN/ref=sr_1_1)
    - `3D-Spieleprogrammierung mit DirectX 9 und C++` (ISBN: 978-3446405967) by  David Scherfgen is nowadays deprecated but I wanted to mention it, as I always wanted to buy and read it. [[Amazon Link]](https://www.amazon.de/3D-Spieleprogrammierung-mit-DirectX-9-C/dp/3446405968/ref=sr_1_4)
- Online Guides:
    - [Raw DirectX 12](https://alain.xyz/blog/raw-directx12)
    - 3dgep
        1. [Initialize DirectX 12](https://www.3dgep.com/learning-directx-12-1/)
        2. [Rendering](https://www.3dgep.com/learning-directx-12-2/)
        3. [Framework](https://www.3dgep.com/learning-directx-12-3/)
        4. [Textures](https://www.3dgep.com/learning-directx-12-4/)
    - [Learning Guide by RYOSUKE](https://whoisryosuke.com/blog/2023/learning-directx-12-in-2023/)
- YouTube Tutorials:
    - [Let's Study | DirectX12 | Intro To 3D Game Programming](https://www.youtube.com/watch?v=3Ow6DsJjIZI)
    - [Beginner tutorial: Your first DirectX 12 application in C++ (Part 1: Project Setup)](https://www.youtube.com/watch?v=3ubqb13Cix4&list=PLD3tf_aBsga1A9B7UoDkM-yObxlLh9pku)
    - [C++ DirectX 12 Game Engine - [S01E01] - Creating Our First Window](https://www.youtube.com/watch?v=2vrEIhAajhM)
    - [Beginner C++ Game Programming Tutorial 0 DirectX [Introduction/Setup]](https://www.youtube.com/watch?v=PwuIEMUFUnQ&list=PLqCJpWy5FohcehaXlCIt8sVBHBFFRVWsx)
    - [Your first triangle in DirectX 12](https://www.youtube.com/watch?v=7kPlfH8mOWE)
    - [Game Engine Programming 029.1 - Setting up graphics rendering | C++ Game Engine](https://www.youtube.com/watch?v=mrxTQAtNFuc&list=PLU2nPsAdxKWQw1qBS9YdFi9hUMazppjV7)
    - [I.0 - Introduction [EN] | DirectX 12 Advanced Tutorial](https://www.youtube.com/watch?v=4nxVCn80BkM&list=PL-m4pn2uJvXGgLezWF3tKWc4Frzc8PzvW)
    - [C++ 3D DirectX Tutorial [Introduction] 0](https://www.youtube.com/watch?v=_4FArgOX1I4&list=PLqCJpWy5Fohd3S7ICFXwUomYW0Wv67pDD)
    - [5 Steps To Start Learning DirectX11](https://www.youtube.com/watch?v=O5qT7HGr_Ek)
    - [DirectX12 3D Game from scratch in C++ (Project Setup Part 1 and stream stuff)](https://www.youtube.com/watch?v=ftf3wDH_WVY)
- Udemy Courses:
    - [The Complete Course of Microsoft DirectX 2025](https://www.udemy.com/course/directx-course/)
    - [Advanced game programming with DirectX 11](https://www.udemy.com/course/advanced-game-programming-with-directx-11/)
- General Informations:
    - [DirectX graphics and gaming](https://learn.microsoft.com/en-us/windows/win32/directx)
    - [Wikipedia](https://en.wikipedia.org/wiki/DirectX)
    - https://visualstudio.microsoft.com/de/vs/features/directx-game-dev/
    - [Article: `GDC 2026: Evolving DirectX for the ML Era on Windows`](https://developer.microsoft.com/en-us/games/articles/2026/03/gdc-2026-evolving-directx-for-ml-era-on-windows/#:~:text=DX%20Linear%20Algebra%20adds%20first,with%20DirectX%20Compute%20Graph%20Compiler)
    - [Direct Input vs Xinput](https://www.powera.com/support/pc-product-support/understanding-directinput-xinput/)
    - [Important Changes from Direct3D 11 to Direct3D 12](https://learn.microsoft.com/en-us/windows/win32/direct3d12/important-changes-from-directx-11-to-directx-12#:~:text=Direct3D%2012%20is%20a%20return,and%20tables%20for%20resource%20access.)
- Repos:
    - https://github.com/microsoft/directxtk12
    - https://github.com/microsoft/directxtk
    - https://github.com/naxl/directx12offline/
- Examples:
    - [Diligent Engine](https://diligentgraphics.com/diligent-engine/architecture/d3d12/) ([or directly here to the samples](https://diligentgraphics.com/diligent-engine/samples/))
    - [DirectX-Graphics-Samples](https://github.com/microsoft/DirectX-Graphics-Samples) ([see MiniEngine](https://github.com/Microsoft/DirectX-Graphics-Samples#miniengine-a-directx-12-engine-starter-kit))
    - [Graphics Programming Weekly Database](https://www.jendrikillner.com/article_database/)
- Others:
    - [DirectX-Specs](https://microsoft.github.io/DirectX-Specs/)
    - [Direct3D 11.3 Functional Specification](https://microsoft.github.io/DirectX-Specs/d3d/archive/D3D11_3_FunctionalSpec.htm)
    - [Developer and Optimization Guide for Intel® Processor Graphics Gen11 API](https://www.intel.com/content/www/us/en/developer/articles/guide/developer-and-optimization-guide-for-intel-processor-graphics-gen11-api.html)
    - [RDNA Performance Guide](https://gpuopen.com/learn/rdna-performance-guide/)
- CMake
    - [Introduction to CMake Crash Course [YouTube]](https://www.youtube.com/watch?v=7YcbaupsY8I&list=WL&index=4)
    - [Build, install and find C/C++ dependencies, CMake and find_package](https://www.youtube.com/watch?v=6GkZnII8Jss&list=WL&index=5&t=227s)
- Setup
    - [Build & Debug C++ on WSL 2 (Windows 11) — Visual Studio & VS Code (Step-by-Step)](https://www.youtube.com/watch?v=XnD35kvIN1U)









