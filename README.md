# RedguardNew

A sourced code recovery and 64-bit Windows port project of _The Elder Scrolls Adventures: Redguard_.

The original _The Elder Scrolls Adventures: Redguard_ is Copyright (c) 1998 Bethesda Softworks

This repository contains no original _The Elder Scrolls Adventures: Redguard_ files. The source code in this repository, while intended to be functionally identical to the original code, is _not_ the original source code for the game. The executable created by building the code in this repository will _not_ be the same as the one shipped with the original game, and can _not_ be used for playing _The Elder Scrolls Adventures: Redguard_ if you don't also own the original game.

This source code recovery project and Windows port of _The Elder Scrolls Adventures: Redguard_ is a non-commercial hobby project, as regulated by Swedish consumer law, and is unaffiliated with Bethesda Softworks.

![Screenshot of RedguardNew](screenshot.png?raw=true "Screenshot of RedguardNew")

## Project description

RedguardNew is a drop-in replacement for the original `RGFX.EXE` executable installed by the 3Dfx version of _The Elder Scrolls Adventures: Redguard_. It is a 64-bit Windows program with a built-in 3Dfx emulator. Rendering is done through Direct3D 11, audio playback through XAudio2, and keyboard input through Raw Input.

The source code has been created by writing new C code for the functions found in `RGFX.EXE` with the goal that the recovered C functions will, for every conceivable input, produce the same output and the same side effects as the machine code of the original game did. The recovered functions have then been modified to handle 64 bit pointers and the input and output subsystems have been ported to modern Windows APIs.

## System requirements

- Windows 11 (the game might very well work on earlier Windows versions, but that is untested).
- Retail CD or GOG version of the original _The Elder Scrolls Adventures: Redguard_. The Steam version of the original game is the software rendered version, not the 3Dfx version, and can not be used out-of-the-box with RedguardNew.

## Installation instructions

1. Copy the file `RedguardNew.exe` into the folder where you have installed the original game, next to `RGFX.EXE`.
2. (Optional) If you have the retail CD version of _The Elder Scrolls Adventures: Redguard_, rip CD2 to .cue/.bin format, name the file pair `RedguardCD2.cue` and `RedguardCD2.bin`, and place them in the same folder as `RedguardNew.exe`.
3. Run `RedguardNew.exe`.

## Build instructions

This repository contains the source code for RedguardNew. To build it, you will also need several of the emulation libraries from the sister repository `Emulation`, found here: https://github.com/MvonSchantz/Emulation. Place the content of the two repositories next to each other, like this:

```
+-- Emulation
|   |
|   +-- Console
|   +-- Direct3D11
|   +-- Dos
|   +-- GameInput
|   +-- GamePort
|   +-- Glide2xEmulator
|   +-- Iso9660
|   +-- KeyboardRawInput
|   +-- LibPNG
|   +-- MCGA
|   +-- MilesSound
|   +-- Smacker
|   +-- WatcomDos
|   +-- XAudio2
|   |   ...
|   +-- GameInput4Sdk.props
|
+-- RedguardNew
    |
    +-- RedguardNew
    +-- RedguardNew.Test
    +---RedguardNew.sln
```

To build RedguardNew and several of the emulation libraries, you also need the GameInput 4 SDK. Download it from NuGet (tested with 4.1.324): https://www.nuget.org/packages/Microsoft.GameInput. Set the path to where you installed it in `GameInput4Sdk.props` (found in the root of the `Emulation` repository). The GameInput SDK distributed with Visual Studio is generally _not_ compatible with the code in this repository.

Open `RedguardNew.sln` in Visual Studio (tested with Visual Studio 2022, but other versions will likely work, too) and build it. Several configurations are available, but x64 Release builds are recommended for best performance.

## Frequently (or not so frequently) asked questions.

Actually, no one's asked any of these, though I'm telling myself that could be because I've already provided the answers to them here.

### What are the reasons for this project?

Mainly three reasons, and the first is very simple: it's fun. I've been interested in software development for forty years, in source code recovery for thirty-five, and in the Elder Scrolls games for thirty years. Combining those three interests into a hobby was just natural, once I had the time, the resources and the experience to do so.

The second reason is equally simple, though somewhat more strange: I want to play _The Elder Scrolls Adventures: Redguard_. That's right - I've never played the game before. Back at the end of the DOS era, I actually began to play it on my Voodoo 2 DOS gaming/development rig, but I didn't come very far until I switched my machine to Windows NT. And while I'm one of those people who actually like Windows (NT and its descendants, that is, not 95 or its evil siblings), it came with its own set of restrictions that made playing DOS games... unpleasant. I never bothered finishing playing _The Elder Scrolls Adventures: Redguard_, but I always wanted to. Today, DOSBox and 3Dfx emulators are pretty good, but it's still not the native experience, and I never really felt it was worth the hassle to play through the full game on an emulator. RedguardNew provides a solution for that. Being a native Windows port, I can just run it and play the game at full speed and with responsive controls, the way it felt back when I ran it on a real DOS machine, and the way I never quite managed to get it to feel in DOSBox.

And the third reason? I like a good challenge. I've dabbled in source code recovery for games many times throughout the years, but never actually completed a project. It's hard. It takes time. But it's oh so rewarding when you succeed.

### Why didn't you do a byte identical recovery?

Believe me, I would have loved to do that. I've studied multiple source code recovery projects that aim for byte identical recoveries (that is, the recovered code, when compiled with the same compiler used to build the original game, produces an executable that is byte identical to the original executable). I am so impressed with people who succeed with that. Also, byte identical recoveries have one huge advantage over recovery projects like mine, that only strive for functional identity: a byte identical recovery is trivially easy to prove correct.

But recovering code that compiles identically to how the original code compiled comes with its own set of problems, of which I want to talk about three.

First, you need the original compiler. If you don't have it, you simply can't prove the code you write compiles to the same machine code sequences the original did. I know _The Elder Scrolls Adventures: Redguard_ was built with Watcom C, and I strongly suspect it was built with Watcom C 11A, though I don't know for sure. And without knowing for certain, byte identical recovery is just a pipe dream.

Second, you need to find the correct combination of source code statements and compiler options to produce the same machine code sequence as the original did. This is hard, and it takes enormous time. Where writing functionally identical code takes three or four passes (a first rough pass based on decompilation, a second pass to audit your code against the disassembly, and one or more additional passes when you play the game and realize your code was buggy), recovering the original source code can take hundreds or even thousands of attempts per function, if the function is large. While not impossible, that is too large a task for me. I just don't have time for it. While I'd love to do that (and perhaps at some point in the future I will, for one game or another), it wasn't an option for me at this time.

Third, and least important, is the legal aspect. The original source code for a game is either owned by the developer of that source code, or it is sold to someone else. Either way, someone owns it, and if you recover the original source code, you can't publish it unless first given permission by the owner, because then you'd be publishing something someone else is owning, and that's copyright infringement. Now, I know Bethesda Softworks is generally pretty friendly with the community, and Swedish law does explicitly permit reverse engineering when the purpose is to make something that doesn't work, work (like making a DOS game work on Windows), but it still wouldn't feel right to publish their original source code. That left me with two options: either keep the recovered code for myself, or simply don't do a byte identical recovery. I choose the latter.

On top of these three problems, you also have to remember the reason I started this project: to be able to play _The Elder Scrolls Adventures: Redguard_. To do that, I don't need a byte identical recovery. In fact, if I did a byte identical recovery, I still would have to go through DOSBox to play it, which defeats the purpose. Porting the game to Windows was always the idea, and that meant it could never be byte identical to the original game, anyway.

### Is the project complete? Is the game playable?

That's two questions. No, and sort of. Honestly, I don't think this is the kind of project that can ever be _complete_, but it can reach a state where you're only fine tuning it. I don't think we're quite there yet, but you _can_ play it. Well, I say that without actually having played it yet, so take my words with a grain or salt. You can start the game, and to me, everything seems to be working. But I haven't had time to play through the full game, and I'm sure things are broken here and there. Also, remember that I never played through the full original game. That means I don't always know how the game is supposed to work. There could be things that are totally broken that I don't even notice, because I think that's how they're supposed to work. But the short answer is this: it's playable enough that you can try it, but don't expect to be able to complete it.

### Can I use RedguardNew with the Steam version of _The Elder Scrolls Adventures: Redguard_?

Yes, and not really. The Steam version of the game is the original non-3Dfx software rendered version (`RG.EXE`), and RedguardNew is a Windows port of the 3Dfx version (`RGFX.EXE`). The non-3Dfx version of the game lacks certain files required for the 3Dfx version, and so, RedguardNew will exit with an error if you try to run it with the Steam version.

That said, there's nothing technically that would stop you from patching the Steam version with the missing files. Specifically, that's the `fxart` folder from the 3Dfx version of the game. The problem is that the only legal way to get hold of those files is to buy the 3Dfx version of the game (today, that probably means buying the GOG version), and once you've bought the 3Dfx version, patching the Steam version with the 3Dfx file makes no logical sense, since you can just run the GOG version, now that you own it.

### I don't hear any music in the game, and the movies don't work. Why is that?

That's probably because RedguardNew couldn't find the CD image of the second disc of the original game, which contains both its video files and its music tracks. Or, it could be that you've turned off both your speakers and your monitor, but that's a less likely explanation than the first.

For the GOG version of _The Elder Scrolls Adventures: Redguard_ RedguardNew auto detects the disc image supplied with the game. It is named `game.ins`/`game.gog` and is located in the folder above Redguard. For the retail CD version of the game, you have to provide the disc image yourself by ripping CD2 to BIN/CUE format and placing the files, named `RedguardCD2.cue`/`RedguardCD2.bin`, in the same folder as `RedguardNew.exe`.

### The game crashes.

I'm sure it does. Also, that's not a question.

### What's so special about that 3Dfx emulator?

Well, to me as an old-school graphics programmer, this is a fun one. As you might know, the original 3Dfx 3D accelerator cards were accessed through a driver known as Glide. On Windows, the Glide driver was supplied as files named `glide.dll`, `glide2x.dll` and `glide3x.dll`, with the Glide 2.x version arguably being the most popular. Today, most people encounter `glide2x.dll` as a 3Dfx emulator (like nGlide or dgVoodoo 2) and not as the original hardware driver, where the 3Dfx emulator takes the calls the game originally made to 3Dfx hardware boards like the Voodoo Graphics, Voodoo Rush, and Voodoo 2, and translate them into calls to modern hardware agnostic APIs like Direct3D, OpenGL or Vulcan. This is what makes it possible to still play old Glide games that were written to be 3Dfx exclusive.

But that's not _quite_ how the Glide2xEmulator library used by RedguardNew works. Yes, it is a 3Dfx emulator, and it does render Glide calls through Direct3D 11, but unlike Glide wrappers like nGlide or dgVoodoo 2, it does not translate the Glide 2.x calls to Direct3D calls. Instead, it's essentially a software emulator of the Voodoo 2 card that's written to run mostly on the pixel shader of a modern graphics card. When a game requests Glide to draw a triangle, Glide2xEmulator doesn't send a triangle to the Direct3D frame buffer. Instead, it sends the state setup data to the pixel shader, which rasterizes the triangle. The pixel shader does it all: scissoring, clipping, culling, interpolation, texture sampling, depth/color/alpha reads and writes, and everything else the original Voodoo 2 hardware did.

Perhaps that sounds like nonsense, but it comes with some real advantages, and with some disadvantages you should be aware of. Using a software emulator, Glide2xEmulator can do things no Glide wrapper could ever do. The 3Dfx boards were some of the earliest consumer 3D accelerators made. This was an age of experimentation, and they had a few functions that were dropped when 3D technology evolved. One of those was edge antialiasing. On 3Dfx cards, you didn't turn on or off antialiasing for the entire scene using multi- or super sampling. No, on 3Dfx cards, you explicitly told the hardware to draw one or more edges of a triangle antialiased. Yes, that's right - you could draw a triangle with two antialiased sides and one without antialiasing. This is not something that can be done on modern 3D cards, and for this reason, most 3Dfx emulators that just wrap and translate the Glide calls to other APIs simply ignore antialiasing, and let the native Windows 3D driver render with whatever global antialiasing settings the user has set.

There's absolutely nothing wrong with that. In fact, it looks good. But if you want the authentic experience, you need something else, because no Glide wrapper can provide that with a modern API. But being a software renderer, Glide2xEmulator isn't constricted to what functions the native graphics card provides. It can render whatever it wants. And the support for partial antialiasing is just one example of what is possible with a software 3Dfx emulator that a Glide wrapper can never do. Another would be the way 3Dfx cards dithered their 16 bit frame buffer. That's something you can't really control when translating triangle rendering calls to Direct3D or Vulcan, but it's reasonably easy to do when you write a software renderer.

That's the advantage. As for the disadvantage, that's speed. A Glide wrapper does exactly that: it wraps the Glide API by translating the calls to their Direct3D or OpenGL or Vulcan equivalents. Other than the tiny overhead created by the translation layer, a game running on a Glide wrapper like nGlide or dgVoodoo 2 runs at full, native speed. Today, that could at least in theory mean a thousand fps for an older game.

Being a software emulator, Glide2xEmulator is slow in comparison. It doesn't send triangles to Direct3D. Instead, every pixel is calculated inside the emulator, and that takes time. If you've ever tried the software 3Dfx emulator in DOSBox, you know what I mean: by now you're probably preparing yourself for the joy of gaming at four frames per second! Fortunately, things aren't that bad with Glide2xEmulator, because unlike the DOSBox 3Dfx software renderer, it does not run on the CPU. Instead, Glide2xEmulator runs mostly on the pixel shader of the graphics card, with only some setup being done on the CPU. That means speed is still decent, even if it's nowhere near that which you can get through Glide wrappers.

I don't think either way of doing it is wrong. In fact, I've written Glide wrappers before. They were a lot of fun to create, and they worked well. Glide wrappers most certainly have their place. For RedguardNew, I chose to create a software emulator instead. The fps, you ask? I'm typically seeing between 30 and 60 frames per second on my machine. It's a far cry from a thousand, but it's perfectly playable. In fact, I'd say it's roughly on par with the performance you got out of a real 3Dfx Voodoo 2 card when playing the original game back in the day.

### Can I play the game with a real 3Dfx driver instead of with the emulator?

You can, if you build the game yourself. Perhaps you still have a real 3Dfx board laying around, or more likely, you want to use a Glide wrapper for better performance.

To build a version of RedguardNew that calls `glide2x.dll` instead of handling the Glide API calls through its built-in 3Dfx emulator, switch from referencing `Glide2xEmulator` to `Glide2xHardware`. The `Glide2xHardware` library is a thin wrapper that forwards the game's Glide calls to the 3Dfx Glide 2.x driver, and it is API compatible with `Glide2xEmulator`, so you don't need to change the headers. Just change the project reference for `RedguardNew` from `Glide2xEmulator` to `Glide2xHardware` and rebuild.

That said, you may or may not like the experience. While I used both nGlide and dgVoodoo 2 extensively during early development, they come with their own share of problems. That's not a sleigh on those projects - they're great, and I admire them both - but the simple truth is that they don't work that well with RedguardNew. Later versions of nGlide tend to crash, and dgVoodoo 2 seems to not forward keyboard input properly to the game, so actually controlling it is impossible. The best Glide wrapper I've found is nGlide 1.0, which does seem to work without crashes. And of course, if you have a real 3Dfx board, that'd be even better!

Also, don't expect a thousand fps even from a Glide wrapper. The truth is that the game code itself limits RedguardNew to less than 100 fps. And I strongly suspect that if it were to run much faster than that, any subsystem depending on timing would break. So, while a Glide wrapper probably will be faster than the built-in Glide2xEmulator library, it won't be _that_ much faster.

### Any recommendations for getting the best experience when playing the game?

Drink coffee. And also, change the resolution and the Glide2xEmulator resolution multiplier. The resolution is set in the `[3dfx]` section of Redguard's `SYSTEM.INI` file. Look for a key named, you guessed it, `resolution`. It can take the following values (no other values are supported):

| Value | Resolution |
|-------|------------|
| 3     | 512x384    |
| 7     | 640x480    |
| 8     | 800x600    |
| 9     | 960x720    |
| 12    | 1024x768   |
| 13    | 1280x1024  |
| 14    | 1600x1280  |

Preferrably, you want to match the native resolution of your monitor, and if that's not possible, go for a slightly higher resolution, which Glide2xEmulator will then downscale to fit on your screen.

The Glide2xEmulator resolution multiplier can be used to tweak this, but doing so requires recompilation of RedguardNew. Currently, it is set to 3, which means setting resolution 7 in `SYSTEM.INI` results in RedguardNew running at 1920x1440, which is perfect for a 1440p monitor.

### What did you learn from this?

So much. I learned what works, what doesn't work, and what's in between. This project was always intended to be a challenge, and given that I wasn't even sure it'd be possible, I'm amazed how well it went. Still, some things were harder than others, and there are certainly things I'd do differently if I had to do it all over again.

Perhaps the biggest problem was that I wanted to do the 64 bit port simultaneously with the source code recovery. That was just a bad idea. I mean, it _did_ work, but it cost _so_ much time. When you begin to recover the data structures for the program, you do so by looking at how the functions you've recovered use them: a store of a 32 bit register means the field is 32 bit, and an addition of two fields means they're probably typed int. Probably.

That's the problem. C is just as capable at doing pointer arithmetics as it is at doing integer math. That the recovered code adds to numbers is just a hint that those numbers are integers. It's not proof. And early in the project, when you've only recovered a few functions, the behaviour of those few functions are all you have to go on when deciding if a field is an integer or a pointer.

If you were recovering the code as 32 bit, that wouldn't be a problem. In a 32 bit Windows program, as in a 32 bit DOS program like Redguard, there's no functional difference between an int and a pointer. In a 64 bit port, though, there is.

Having only a few functions recovered when I had to decide how to structure the recovered data made it much, much more likely that I'd make the wrong choice. If I had had all the functions available to study, determining which fields were numbers and which were pointers would have been much easier. Of course, such a decision is not set in stone. You can always change an int to a pointer, if that's what you want to do. But by the time you discover that you have to, you have probably recovered a lot of other code that depends on that wrong choice you made earlier, and then you have to rework that code, too. Getting it right early saves time. If I had to redo the project all over, I would have recovered it as a 32 bit Windows program first, and only when it was fully recovered would I have ported it to 64 bit. Still, I wanted a challenge, and I certainly got one.

### How did you do it?

When I started the project several years ago, I spent a few months manually recovering functions from `RGFX.EXE` by studying disassembly and decompiled code. This was a _very_ slow process. Don't get me wrong - it was fun. In fact, it was _too_ much fun. I have a job and a house and three kids, and they're all more important than my hobbies (though not in the order I listed them). I could easily have spent my entire waking time diving through assembly listings for the game, trying to figure out what it all meant. But that would mean neglecting that which was more important, and I didn't want to do that. So after a couple of month's work on recovering the source code for _The Elder Scrolls Adventures: Redguard_, I paused the project.

A couple of months ago, I decided to resume it, and see if I could use AI as a tool to help me. After all, it is something of a truism in cognitive psychology that a human can only hold five to seven things in their minds simultaneously, and even a moderately complex function references more addresses than that. Computers are pretty dumb, but they're really good at keeping track of large numbers of numbers. I wanted to see if a combination of my experience as a software developer and the AI's ability to reason about large numbers of factoids could speed up the source code recovery.

It did. It really did. I feel this combination was close to perfect. I was still in control. I made all the decisions. I directed the project and I interpreted the result. But at the same time, the AI did the boring bulk job of transcribing assembly code to C.

Once I had the code recovered, I began to port it to modern Windows by, very carefully, replacing calls to old hardware interrupts, DOS and DMPI routines, and third party libraries, with my own libraries that emulated those calls. Glide2xEmulator was one of them, but there was also MilesSound for emulating Miles Sound System calls, Smacker for emulating the Smacker API, a whole host of low level emulation libraries for replacing hardware keyboard and gameport access, and much more. If you're interested, take a look at the sister repository named `Emulation`.

### How long did this take?

That depends on how you look at it. If you only count the time since I restarted the project, I've spent about two months on it. Of course neither I nor the AI worked 24/7 on it, so if you want to count hours instead, I'd say it took about 1,500 hours.

### Was it worth it?

I would say, so, yes. I've had a lot of fun, and I've learned so much. My three goals were to have fun, to be able to play _The Elder Scrolls Adventures: Redguard_ without hassle on modern Windows, and to be challenged, and I've achieved all those.

### Is this AI slop?

AI, absolutely. Well, part of it, at least. Slop? You'll have to be the judge of that.

Let's be clear on one thing, though: this is not a press-a-button-for-Claude decompilation. This is a rigorous and very manual work, assisted by a local open source AI model (Qwen3.8-Flash-Next) running on my own machine. I've not used any commercial AI service, and I've never paid OpenAI or Anthropic a single krona.

AI is a tool, and when it's used as a tool, it's good. If you use it as a shortcut or as a way to avoid having to think for yourself, that's a whole other matter, but that's not the case with this project. I'm a professional software developer, and I know for a fact how AI is used in the software industry. Literally everyone in my line of work uses AI tools to enhance their own coding skills today, and that's no different from when we started to use refactoring software, or code completion, or IDEs, or even compilers. Every such tool enhanced our abilities as developers to do our jobs. They took away the boring and the routine that cost time and made mistakes more likely to happen. AI is just another such tool. I, like virtually all professional software developers today, use it daily in my work, so why shouldn't I use it when I develop software at home, too? After all, this isn't the 20th century anymore. These days, we don't write our novels by chiseling them out of stone, and we don't manually write switch statements over an enum when an AI can do it for us.

### Can I report a bug or provide a pull request?

Sure. But don't be offended if I don't respond. This is a hobby project, and I do it because it's fun. I'm not going to promise I'll handle bug reports and pull requests on a regular basis, because that'd make me feel beholden to anyone reporting them or sending them in.

Please don't get me wrong. If you find a bug, you're absolutely allowed to report it or fix it. But I want to set my own pace for this project, and while I might respond, I also might not.

### Where are the source code comments?

Gone.

Seriously, before publishing the code, I went through some of them and it was clear to me most were worse than useless. There was a lot of speculation, stale information and factually wrong discussions. Beyond that, they also contained a lot of personal data I didn't want published for privacy reasons. So, since the information in them was of little use anyway, I decided to strip them out. I kept the address comments, but beyond that, the code base has been deliberately cleaned of comments.

Sorry.

### Will you do other source code recovery or port projects?

Possibly. Probably. I'm not going to tell you right now. But it's not like my interest for the subject has vanished. Perhaps I'll recover the source code for another Bethesda Softworks 32 bit DOS game, since by now, I know that ecosystem quite well. Or I'll recover the code for a Windows game from an entirely different company, just to do something different.

If and when such a project gets done, I'll tell you, but not before that.

### Who are you?

I'm... me. I've been working professionally as a software developer for 35 years. For a large part of that time I ran my own business, but these days, I work as senior developer at a large Swedish corporation.

Beyond doing source code recovery as a hobby, I'm also an author. For thirty years, I've written books in my _Lords of the Stars_ hard science fiction universe, though since you're here for Redguard, you might be more interested in my dark fantasy/horror novel _Echoes of Fallen Gods_.

All my stories can be read for free (like I said, writing is just another hobby) on Wattpad (https://www.wattpad.com/user/MvonSchantz) or Inkitt (https://www.inkitt.com/MvonSchantz). You can also listen to full audiobooks of some of my stories on YouTube (https://www.youtube.com/@LordsOfTheStars).

`</shameless_plug>`