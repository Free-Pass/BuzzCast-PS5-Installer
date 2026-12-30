import AppKit
let navy=0x091328, white=0xF5F8FF, muted=0xAEBDDA, mint=0x58E9BD, blue=0x79B9FF, amber=0xFFCA72
func color(_ n:Int)->NSColor{ NSColor(srgbRed:CGFloat(n>>16)/255,green:CGFloat((n>>8)&255)/255,blue:CGFloat(n&255)/255,alpha:1) }
func render(_ name:String,_ title:String="",_ a:String="",_ b:String="",_ kind:Int=0){
 let w=name=="icon" ? 512:1920,h=w==512 ? 512:1080
 let ctx=CGContext(data:nil,width:w,height:h,bitsPerComponent:8,bytesPerRow:4*w,space:CGColorSpace(name:CGColorSpace.sRGB)!,bitmapInfo:CGImageAlphaInfo.premultipliedLast.rawValue)!
 NSGraphicsContext.current=NSGraphicsContext(cgContext:ctx,flipped:false)
 func box(_ x:CGFloat,_ y:CGFloat,_ width:CGFloat,_ height:CGFloat,_ r:CGFloat,_ c:Int){
 color(c).setFill();NSBezierPath(roundedRect:NSRect(x:x,y:CGFloat(h)-y-height,width:width,height:height),xRadius:r,yRadius:r).fill()
 }
 func label(_ x:CGFloat,_ y:CGFloat,_ s:String,_ size:CGFloat,_ c:Int,_ bold:Bool=false){
 let t=NSAttributedString(string:s,attributes:[.font:NSFont.systemFont(ofSize:size,weight:bold ? .bold:.medium),.foregroundColor:color(c)])
 precondition(x+t.size().width<CGFloat(w)-60,s)
 t.draw(at:NSPoint(x:x,y:CGFloat(h)-y-t.size().height))
 }
 func remote(_ x:CGFloat,_ y:CGFloat,_ k:CGFloat){
 box(x,y,204*k,400*k,86*k,0x354A70)
 box(x+6*k,y+6*k,192*k,382*k,80*k,0x152341)
 box(x+33*k,y+23*k,138*k,138*k,69*k,0xB23154)
 box(x+33*k,y+16*k,138*k,138*k,69*k,0xFF5065)
 box(x+62*k,y+39*k,48*k,12*k,6*k,0xFFB2B7)
 for (i,c) in [0x51AAFF,0xFFA442,0x63D78A,0xF9D853].enumerated(){box(x+39*k,y+(181+CGFloat(i)*44)*k,126*k,30*k,14*k,c)}
 }
 box(0,0,CGFloat(w),CGFloat(h),0,navy)
 if w==512{remote(147,42,1.07)}
 else{
 let ready=name.hasPrefix("ready"), accent=ready ? mint:kind==0||kind==2 ? amber:blue
 remote(123,67,0.24)
 label(200,88,"BuzzCast",42,white,true);label(410,92,"PS5 Installer",36,muted)
 label(1512,100,"LOCAL    /    v1.0",27,muted,true)
 box(120,207,1680,606,46,0x12213E)
 box(1402,284,324,452,160,0x192F52)
 remote(1462,307,1)
 box(193,287,20,20,10,accent)
 label(232,276,ready ? "INSTALLATION VERIFIED":kind==3 ? "CONFIRMATION":"PS5SX3    /    PPSA99303",30,accent,true)
 label(187,342,title,79,white,true)
 label(193,484,a,36,white);label(193,544,b,33,muted)
 box(193,648,1114,2,1,0x34476A)
 label(193,690,ready ? "PS5SX3 1.0     /     BuzzCast v2     /     Up to "+(name=="ready8" ? "8":"4")+" players":kind==3 ? "Only eboot.bin will be replaced.":"Local check   •   BuzzCast v2 included",33,accent,true)
 let actions=kind==3 ? "✕   Confirm          ◯   Cancel":kind==4 ? "Please wait…":"□   Check again"+(kind==1 ? "          ✕   Install v2":kind==2||ready ? "          △   Restore original PS5SX3":"")
 label(125,893,actions,34,white,true)
 if kind != 4 {label(1415,900,"PS   /   Close app",28,muted)}
 }
 ctx.flush()
 if w==512||name=="ready8"{
 let png=NSBitmapImageRep(cgImage:ctx.makeImage()!).representation(using:.png,properties:[:])!
 try! png.write(to:URL(fileURLWithPath:w==512 ? "sce_sys/icon0.png":"preview.png"))
 }
 if w==512{return}
 let p=ctx.data!.assumingMemoryBound(to:UInt32.self)
 var r=[UInt32](),i=0
 while i<w*h{let s=i;i+=1;while i<w*h && p[i]==p[s]{i+=1};r.append(UInt32(i-s));r.append(p[s])}
 precondition(r.count<524288)
 try! r.withUnsafeBytes{Data($0)}.write(to:URL(fileURLWithPath:"assets/"+name+".ui"))
}
render("icon")
for n in ["4","8"]{render("ready"+n,"Ready to play","BuzzCast starts automatically with compatible Buzz! games.","Press L1 + R1 + touchpad in-game and open Game › BuzzCast.",2)}
render("checking","Checking installation…","Reading PS5SX3 and your BuzzCast settings.","This check leaves all files unchanged.",4)
render("busy","Applying changes…","Verifying files and backing up your current version.","Keep the installer open until the process finishes.",4)
render("off","BuzzCast is off","Version 2 is installed. Open Settings › BuzzCast in PS5SX3.","Select Automatic and restart your game.",2)
render("config","Check your settings","BuzzCast v2 is installed. Verify your settings in PS5SX3.","Check the rpcs3 folder and your data location.",2)
render("blocked","Access denied","The installer could not read PS5SX3 in /data/homebrew/.","Check folder access and try again.")
render("missing","PS5SX3 not found","Missing eboot.bin in /data/homebrew/PPSA99303/.","Check the folder or install PS5SX3 first.")
render("unknown","Unknown version","This eboot.bin does not match a supported version.","The installer will leave it in place.")
render("official","Original PS5SX3 1.0","This version supports BuzzCast v2.","Close PS5SX3 before installing.",1)
render("legacy","BuzzCast v1 installed","Upgrade to v2 to enable automatic startup.","Close PS5SX3 before updating.",1)
render("install","Install BuzzCast v2?","The installer will back up your current version.","Your games, saves and settings will stay in place.",3)
render("restore","Restore PS5SX3 1.0?","The installer will back up v2 and restore the original build.","BuzzCast will no longer be available in games.",3)
render("error","Check the installation","The installer could not verify the change.","Check free space and folder access, then scan again.")
