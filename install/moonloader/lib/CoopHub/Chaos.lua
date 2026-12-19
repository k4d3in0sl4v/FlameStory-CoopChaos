local setting=setting
local state,reply
-- MoonLoader recreates the Lua VM on load. Keep the switch for this GTA
-- process only, independently for the host and for offline play.
local ffi=require("ffi")
ffi.cdef[[
 unsigned long __stdcall GetCurrentProcessId(void);
 unsigned long __stdcall GetEnvironmentVariableA(const char*,char*,unsigned long);
 int __stdcall SetEnvironmentVariableA(const char*,const char*);
]]
local kernel=ffi.load("kernel32")
local prefix="CoopHubChaos_"..tonumber(kernel.GetCurrentProcessId()).."_"
local function resume(role)
 if role~=1 and role~=0 then return false end
 local buf=ffi.new("char[2]")
 return kernel.GetEnvironmentVariableA(prefix..role,buf,2)==1 and buf[0]==49
end
-- CoopChaos • effect numbers follow https://zolika1351.pages.dev/chaos/gtasa
local function get(k,d,a,b) return math.min(b,math.max(a,setting(k,d))) end
local function save(k,v) setting(k,0,v) end
local hotkey=get('MenuKey',121,1,255)
local duration,interval=get("Duration",0,0,120),get("Interval",30,5,300)
local hud=get("HUD",1,0,1)==1
local lengths={ [200]=30,[206]=30,[207]=120,[386]=60,[492]=60,[268]=0.2,
 [158]=120,[538]=120,[151]=30,[37]=60,[150]=30,[240]=5,[315]=30,[347]=60,
 [491]=120,[511]=60,[543]=120,[39]=30,[84]=30,[101]=10,[105]=30,[164]=30,
 [166]=30,[209]=60,[243]=30,[244]=30,[245]=10,[252]=15,[262]=60,[349]=20,
 [351]=240,[358]=30,[359]=30,[426]=30,[475]=60,[537]=60,[558]=60,[34]=30,
 [46]=60,[78]=15,[79]=30,[106]=30,[139]=30,[143]=30,[165]=30,[168]=60,
 [217]=60,[228]=30,[229]=30,[356]=30,[408]=60,[422]=45,[444]=30,[477]=60,
 [601]=90,[602]=10,[603]=30,[604]=30,[605]=30,[606]=30,[607]=60,[608]=60,
 [609]=30,[610]=60,[611]=60,[612]=60,[613]=120,[31]=60,[94]=30,[241]=60,
 [384]=60,[522]=60,[524]=60,[1]=30,[2]=30,[3]=10,[6]=30,[7]=60,
 [8]=60,[5]=10,[9]=2.5,[11]=60,[27]=60,[28]=60,[29]=60,[30]=60,[32]=60,
 [36]=90,[146]=30,[147]=30,[201]=90,[519]=480,[520]=60,[544]=30,[545]=30,
 [54]=10,[96]=90,[132]=30,[133]=30,[169]=30,[170]=30,[171]=30,[172]=30,
 [173]=30,[174]=30,[175]=30,[176]=60,[177]=60,[178]=120,[179]=60,[225]=30,
 [226]=30,[230]=30,[231]=30,[269]=30,[306]=4,[354]=30,[371]=30,[372]=45,
 [376]=30,[389]=30,[428]=45,[514]=60,[515]=60,[516]=30,[534]=30,[4]=30,
 [13]=10,[14]=10,[20]=240,[26]=120,
}
local list,defs={},{}
local function group(cat,lines)
 for n,mode,name in lines:gmatch("(%d+)([!%.%*%-]) ([^\r\n]+)") do
   local id=tonumber(n)
   assert(not defs[id],n)
   local e={cat,name,get("Effect"..id,(mode=="-" or mode=="*") and 0 or 1,0,1)==1,mode=="!" or mode=="*",id}
   e[6]=lengths[id] or 30;defs[id]=e;list[#list+1]=e
 end
end
group(1,[[
60! Снайперська гвинтівка
61! Гранатомет
62! Гранати
63! Коктейлі Молотова
481! Мініган
127! Перейти на кулаки
158. Без втоми
538. Нескінченне дихання
72* Телепорт на вежу Лос-Сантоса
151- На вежу з невразливістю
157* Телепорт в аеропорт
159* Телепорт у небо
379* Телепорт на Чиліад
35! Рух у зворотний бік
37. Один патрон у магазині
52! Дати броню
64! Відновити здоров’я
65! 1000 одиниць здоров’я
67! Підкинути гравця
71* Загибель гравця
116! Стрибок уперед
118* 25 000 набоїв у кожен слот
145! Втратити 33 здоров’я
150. Невразливість
153! Забрати броню
240. Підйом у повітря
250! Зупинити рух
268- Зупинка часу
315. Прискорення бігу
347. Нескінченні набої
491. Суперстрибок
511. Кровотеча
543. Без лікування
]])
group(2,[[
113! Пробити всі шини
367! Пробити одну шину
200. Літаючі машини
206. Ідеальне керування
207. Їзда по воді
386. Видно лише колеса
492- Вибухи від зіткнень
38! Створити Shamal
87! Випадкове авто
149! Створити Maverick
233! Створити Rhino
373! Створити Dodo
374! Створити бронетранспортер
80! Вимити авто
81! Забруднити авто
82* Підірвати власне авто
39. Обертання транспорту
84. Веселковий трафік
101- Заморозити власне авто
105. Невагомість в авто
114! Полагодити авто
144! Ривок авто вперед
164. Прискорення на клаксон
166- Невидимі автомобілі
209- Заблокувати двері авто
227! Випадковий колір авто
243. Стрибучі авто
244. Легкі підскоки авто
245. Авто на батутах
252. Дзиґа за кермом
262. Зависання машин у повітрі
343! Підкинути транспорт
346! Жовте таксі
349. Круїз-контроль
351. Відімкнути авто
358. Вага авто ×10
359. Вага авто ×2
426. Магніт для авто
475. Невразливе авто
537. Мерехтіння автомобілів
558. Невразливий транспорт
]])
group(3,[[
34. Землетрус
46. Невразливі перехожі
48! Підкинути перехожих
78. Уповільнення часу
79. Прискорена зміна доби
106. Невагомість
139. Неточна стрільба перехожих
140! Світанок о 04:20
141! Вечір о 16:20
143. Швидка гра
165. Поле тяжіння
168. Силове поле
217- Невидимі перехожі
220! Ясна погода
228. Гравітація ×2
229. Гравітація ×10
352! Полудень
353! Північ
356. Випадкова швидкість гри
368! Злива
369! Піщана буря
370! Випадкова погода
408- Час рухається разом з тобою
422. Сильний вітер
444- Надпотужне тяжіння
477. Загальна невразливість
]])
group(4,[[
601. Color Shifter
602- Mom said it's my turn on the pixel
603. Vertical Scrolling Screen
604. shaggy this isn't weed
605. Horizontal Scrolling Screen
606. Very Low Res Gaming
607. Accurate ENB Simulator
608. Real VR Experience
609. Literal Tunnel Vision
610. See More
611. ScreercS
612. FuuF
613. Зсув відтінку на 180 градусів
31. Негатив
94. Дзеркальний екран
241. Перевернутий екран
384. Насичені кольори
522. Чорно-біле кіно
524. Низька роздільність
1. Вертикальний екран
2. Заставка DVD
3- Темрява
6. Кіноформат
7. Сонні повіки
8. Веселковий фільтр
5- Імітація лагів
9- Імітація збою
11. Згасання
27. Червоний екран
28. Рожеві окуляри
29. Нічне бачення
30. Жовтий фільтр
32. Моторошне мерехтіння
36. Приховати HUD
146. Широкий кут огляду
147. Вузький кут огляду
201. Без радара
519. Снігопад
520. Кольорові хвилі
544! Хибний провал місії
545! Хибний успіх місії
]])
group(5,[[
54- Без керування
96. Заборонити спринт
132. Кермо тягне вправо
133. Кермо тягне вліво
169. Без руху вбік
170. Без руху вперед і назад
171. Газ до упору
172. Примусова ходьба
173- Безперервна стрільба
174. Постійне прицілювання
175. Озирнутися
176. Без стрільби
177. Без прицілювання
178. Не озиратися
179. Без гальм
225. Несправний акселератор
226. Гальма впівсили
230. Тремтіння рук
231. Дзеркальне керування
269. Скажене кермо
306. Ручне гальмо
354. Задній хід
371- Заблоковане кермо
372. Половина повороту керма
376- Блокування правого стіка
389. Інверсія керма
428. Ступінчасте керування
514. Затримка керування
515. Невелика затримка
516- Велика затримка
534. Інверсія правого стіка
]])
group(6,[[
4- Нічого
13. Combo Time
14- OMEGA COMBO TIME
20. Інтервал 30 секунд
22! Перезапустити відлік
23! Три випадкові ефекти
24! Очистити ефекти
25! Поновити час ефектів
26- Приховати панель хаосу
]])
local menu,enabled,dirty=false,false,false
local active,seq,nextAt,sendAt={},0,0,0
local prev,host,prevTime,received,span
local recent={}
local personal=get("PersonalChaos",0,0,1)==1
local peers,helloAt,helloState={},0,nil
local personalList,personalAllowed={},{}
local ownCar,needsDriver={},{}
local pending,consumed,order={},{},{}
local function identity(v) return v.id..":"..v.n..":"..v.seed end
local function resetDelivery() pending={};consumed={};order={} end
local function allDriving(driving)
 if not driving then return false end
 for _,peer in pairs(peers)do if not peer.ready or not peer.driving then return false end end
 return true
end
for _,id in ipairs{113,367,80,81,82,101,105,114,144,164,227,252,349,358,359,475}do ownCar[id]=true end
for _,e in ipairs(list)do
 local cat,id=e[1],e[5]
 if ownCar[id] or cat==5 and ({[132]=1,[133]=1,[171]=1,[179]=1,[225]=1,[226]=1,[269]=1,[306]=1,[354]=1,[371]=1,[372]=1,[389]=1})[id] then needsDriver[id]=true end
 if (cat==1 and id~=268) or cat==4 or cat==5 or ownCar[id] or id==38 or id==149 or id==233 or id==373 or id==374 or id==346 or id==87 then
  personalAllowed[id]=true
  personalList[#personalList+1]=e
 end
end
local function clearRound()
 active={}
 resetDelivery();for _,p in pairs(peers)do p.active={} end
end
local function remember(id)
 recent[#recent+1]=id
 if #recent>20 then table.remove(recent,1) end
end
local function find(id)
 for _,v in ipairs(active) do if v.id==id then return v end end
end
local function period()return find(20) and 30 or interval end
local function schedule(t)span=period();nextAt=t+span end
local function add(id,t,sharedSeed)
 if #active>=24 or find(id) then return end
 remember(id)
 seq=seq%65534+1
 local sec=(id==544 or id==545) and 5 or id==9 and 2.5 or defs[id][4] and 2 or (duration==0 and defs[id][6] or duration)
 active[#active+1]={id=id,n=seq,seed=sharedSeed or math.random(1,65535),untilAt=t+sec,len=sec,fresh=true}
end
local function choose(t,driving,regular,used)
 local pool={}
 for _,e in ipairs(list)do
    local id=e[5]
    local carOnly=needsDriver[id]
    if e[3] and (not personal or personalAllowed[id]) and (not regular or e[1]~=6) and (driving or not carOnly) and not find(id) then pool[#pool+1]=id end
 end
 if #pool==0 then return end
 -- Exclude the last 20 starts. If all eligible IDs are recent,
 -- use the least recently played eligible one.
 local last,free={},{}
 for j,id in ipairs(recent)do last[id]=j end
 local oldest=pool[1]
 for _,id in ipairs(pool)do
    if not last[id] then free[#free+1]=id
    elseif last[id]<(last[oldest] or math.huge) then oldest=id end
 end
 if used and #free>0 then
    local unique={}
    for _,id in ipairs(free)do if not used[id]then unique[#unique+1]=id end end
    if #unique>0 then free=unique end
 end
 local chosen=#free>0 and free[math.random(#free)] or oldest
 return chosen
end
local function trigger(id,t,driving)
 if not id then return end
 if id>=22 and id<=25 then remember(id) end
 if id==24 then clearRound()
 elseif id==25 then for _,v in ipairs(active)do if not defs[v.id][4] then v.untilAt=t+v.len end end
 elseif id==23 then for _=1,3 do local n=choose(t,driving,true);if n then add(n,t) end end
 elseif id~=22 then add(id,t) end
end
local function packet(t)
 local z={string.format("%d,%d,%d,%d,%d",enabled and 1 or 0,duration,interval,math.max(0,math.floor((nextAt-t)*1000)),span or interval)}
 for _,v in ipairs(active)do z[#z+1]=string.format("%d,%d,%d,%d,%d",v.id,v.n,v.seed,math.floor(v.len*1000),math.max(0,math.floor((v.untilAt-t)*1000))) end
 return table.concat(z,";")
end
-- Only the host rolls. Reports come with the sender ID assigned by SA:COOP.
local function roster(t,reports)
 for j=1,#reports,2 do
  local id,state=reports:byte(j,j+1)
  if state==48 then peers[id]=nil
  elseif state and state>=49 and state<=51 then
   local p=peers[id] or {active={},recent={}}
   p.seen=t;p.ready=state~=49;p.driving=state==51
   peers[id]=p
  end
 end
 for id,p in pairs(peers)do
  if t-p.seen>5 then peers[id]=nil
  else
   for j=#p.active,1,-1 do if p.active[j].untilAt<=t then table.remove(p.active,j) end end
  end
 end
end
local function rollPersonal(t,driving,manual)
 local common=manual and math.random(1,65535)
 local used={}
 local function roll(car,forced)
  if #active>=24 then return end
  local id=forced or choose(t,car,true,used)
  if id then used[id]=true;add(id,t,common) end
 end
 roll(driving,manual)
 local hostActive,hostRecent=active,recent
 for _,p in pairs(peers)do
  if p.ready or manual then
   active,recent=p.active,p.recent
   roll(p.driving,manual)
  end
 end
 active,recent=hostActive,hostRecent
end
local function broadcast(t)
 if not personal then sendState(packet(t));return end
 local mine=active
 for id,p in pairs(peers)do
  active=p.active
  sendState("P"..string.char(id)..packet(t))
 end
 active=mine
end
local function unpackState(msg,t)
 local individual=msg:sub(1,1)=="P"
 if individual then msg=msg:sub(2) end
 if #msg>1019 or msg:find("[^0-9,;]") then return end
 local entries,seen={},{}
 for line in (msg..";"):gmatch("([^;]*);")do
   local row={}
   for token in (line..","):gmatch("([^,]*),")do
     if #token==0 or #token>6 then return end
     row[#row+1]=tonumber(token)
   end
   if #row~=5 or #entries>=25 then return end
   entries[#entries+1]=row
 end
 local run,d,i,left,cycle=unpack(entries[1])
 if run>1 or d<0 or d>120 or i<5 or i>300 or cycle<5 or cycle>300 or left>cycle*1000 or (run==0 and #entries>1)then return end
 local tmp={}
 for j=2,#entries do
    local id,n,seed,len,ms=unpack(entries[j])
    if (individual and not personalAllowed[id]) or seen[id] or not defs[id] or n>65535 or seed>65535 or len<200 or len>480000 or ms>len then return end
    len=len/1000;seen[id]=true
    local old=find(id)
    local same=old and old.n==n and old.seed==seed
    tmp[#tmp+1]={id=id,n=n,seed=seed,len=len,untilAt=t+ms*.001,fresh=(same and old.fresh) or (not same and ms>0)}
 end
 if run==0 or individual~=personal then resetDelivery() end
 for _,v in ipairs(tmp)do
   local key=identity(v)
   if consumed[key]then v.fresh=false end
   if v.fresh and defs[v.id][4] and not pending[key] and #order<64 then
     order[#order+1]=key
     pending[key]={event=v,expires=t+8}
   end
 end
 personal=individual
 enabled=run==1;duration=d;interval=i;nextAt=t+left*.001;span=cycle;received=t;active=tmp;return true
end
local colors={[27]=0x990000cc,[28]=0x66bc44ff,[29]=0x7200ed18,[30]=0x6400eaff}
-- DirectX operations, selected and parameterized by Lua. Use time relative to the host event.
local filters={
 [27]={21,0},[28]={21,1},[30]={21,2},[29]={20},[31]={19},[94]={1},[241]={11},[384]={18,2},
 [520]={18,16},[522]={16},[524]={9,150},[601]={14},[602]={9,8},
 [603]={7},[604]={8},[605]={6},[606]={9,75},[607]={17,4},[608]={2},
 [609]={5},[610]={10},[611]={3},[612]={4},[613]={15}
}
local function paint(id,a,len,seed,seq)
 local pass=filters[id]
 if pass and filter(pass[1],a,pass[2] or 0) then return end
 if colors[id]then overlay(1,0,0,colors[id])
 elseif id==1 then overlay(2,1/3,1)
 elseif id==6 then overlay(2,1,1/3)
 elseif id==7 then overlay(2,1,.49*math.abs(math.sin(a*.8)))
 elseif id==3 then overlay(1,0,0,0xff000000)
 elseif id==9 or id==5 then filter(22,a,id==9 and seq or 100000+math.floor(a*10))
 elseif id==11 then overlay(1,0,0,math.floor(255*a/len)*16777216)
 elseif id==32 then overlay(1,0,0,math.floor(150+55*math.sin(9*a))*16777216+25)
 elseif id==8 or id==520 then
   local p=a*(id==8 and 2 or 5)
   local function c(x)return math.floor(127+125*math.sin(p+x)) end
   overlay(1,0,0,0x66000000+c(0)+c(2)*256+c(4)*65536)
   if id==520 then overlay(2,1,.1+.08*math.sin(p))end
 elseif id==2 then overlay(3,math.abs((a*.36)%2-1),math.abs((a*.49)%2-1),"DVD    /    VIDEO")
 elseif id==519 then for j=1,130 do overlay(4,(j*.618+math.sin(a+j)*.02)%1,(j*.387+a*(j%4+2)*.046)%1,1+j%3)end
 end
end
local function step(t,role,ready,driving,msg,owner,reports)
 local dt=math.min(.1,t-(prevTime or t));prevTime=t
 if role~=prev or host~=owner then
    resetDelivery();peers={};helloAt=0;helloState=nil;personal=role~=2 and get("PersonalChaos",0,0,1)==1
    reply=nil;enabled=resume(role);active={};received=nil;prev=role;host=owner
    duration=get("Duration",0,0,120);interval=get("Interval",30,5,300)
    math.randomseed(math.floor(t*1000));schedule(t);sendAt=0
 end
 local guest=role==2
 if role==1 then roster(t,reports or "") end
 if guest then
  local state=not ready and 1 or driving and 3 or 2
  if state~=helloState or t>=helloAt then
   sendState("H"..state);helloState=state;helloAt=t+1.25
  end
 end
 local synced=false
 if guest then
  for packetText in msg:gmatch("[^\n]+")do
   if unpackState(packetText,t)then synced=true end
  end
 end
 for key,expires in pairs(consumed)do if t>=expires then consumed[key]=nil end end
 for j=#order,1,-1 do
  local key=order[j]
  if not pending[key] or t>=pending[key].expires then pending[key]=nil;table.remove(order,j) end
 end
 if guest and (not received or t-received>3.5)then enabled=false;active={};received=nil;resetDelivery() end
 local shown=personal and personalList or list
    local status=role<0 and "Канал зайнятий" or guest and (received and "Гість / синхронізовано" or "Гість / немає даних хоста") or role==1 and "Хост / SA:COOP" or "Локальний режим"

 local cmd=0
 if reply then
    local open,d,i,run,show,action,index,busy,newKey,individual=unpack(reply)
    reply=nil
    if open~=nil then
       if newKey and newKey~=hotkey then hotkey=newKey;save('MenuKey',newKey) end
       if not guest and role>=0 then
          if individual~=nil and individual~=personal then
             personal=individual;save("PersonalChaos",personal and 1 or 0)
             clearRound();schedule(t);sendAt=0;action=0;index=0
          end
          if index>0 then local e=shown[index];e[3]=not e[3];save("Effect"..e[5],e[3] and 1 or 0)end
          if i~=interval or d~=duration then
             dirty=true;duration=d;interval=i;schedule(t);sendAt=0
          end
          cmd=action
          if cmd~=0 and cmd~=-2 then run=true end
          if run~=enabled then
             enabled=run
             kernel.SetEnvironmentVariableA(prefix..role,run and "1" or nil)
             clearRound();schedule(t);sendAt=0
          end
          if dirty and (not busy or not open)then save("Duration",d);save("Interval",i);dirty=false end
       end
       if hud~=show then hud=show;save("HUD",show and 1 or 0)end
    end
    
 end
 -- Publish committed settings before the next render.
 shown=personal and personalList or list
 state={role,duration,interval,enabled,hud,status,shown,hotkey,personal}
 if enabled and ready and not synced then
    for id=13,14 do
       local combo=find(id)
       if combo then
          local extra=math.max(0,math.min(dt,combo.untilAt-t+dt))*span*(id==13 and .3 or .6)
          nextAt=nextAt-extra
       end
    end
 end
 for i=#active,1,-1 do if active[i].untilAt<=t then table.remove(active,i)end end
 if not guest and role>=0 then
    if not enabled or not ready then schedule(t)
    elseif cmd==-2 then clearRound();schedule(t);sendAt=0
    elseif cmd~=0 or t>=nextAt then
       if personal then rollPersonal(t,driving,cmd>0 and shown[cmd][5] or nil)
       elseif cmd>0 then trigger(list[cmd][5],t,allDriving(driving))
       else local carOK=allDriving(driving);trigger(choose(t,carOK,false),t,carOK) end
       schedule(t);sendAt=0
    end
    if role==1 and t>=sendAt then broadcast(t);sendAt=t+(enabled and .2 or 2)end
 end
 if not enabled or not ready then
    -- Keep unconsumed events until the player is ready or the event expires.
    return
 end
 -- A one-shot must survive short cutscenes and multiple snapshots per render.
 if guest then
  for _,key in ipairs(order)do
   local item=pending[key]
   local v=item.event
   if not consumed[key] and (driving or not needsDriver[v.id]) then
    effect(v.id,true,v.seed,dt,0)
    consumed[key]=t+30;pending[key]=nil
   end
  end
 end
 local visible=hud and not find(26) and not find(9) and not find(544) and not find(545)
 if visible then overlay(0,0,(nextAt-t)/span,("Наступний ефект через %d с"):format(math.max(0,math.ceil(nextAt-t))))end
 for i,v in ipairs(active)do
    local left=v.untilAt-t
    local age=math.max(0,v.len-left)
    local e=defs[v.id]
    if not e[4] or (not guest and v.fresh) then effect(v.id,v.fresh,v.seed,dt,age)end
    v.fresh=false
    if e[1]==4 then paint(v.id,age,v.len,v.seed,v.n)end
    if visible then overlay(0,i,left/v.len,e[2]..(e[4] and "" or ("   %d с"):format(math.ceil(left))))end
 end
end
return {step=step,hot=function()return hotkey end,draw=function(x,y,d,c)
 if not state then widget(3,"Очікування гри…");return true end
 local current={chaosPanel(x,y,d,c,unpack(state))}
 if current[1]==nil then return true end
 -- Retain pending actions when more than one frame precedes a game tick.
 if reply then
    if current[6]==0 then current[6]=reply[6] end
    if current[7]==0 then current[7]=reply[7] end
 end
 reply=current
 state[2],state[3],state[4],state[5],state[8],state[9]=current[2],current[3],current[4],current[5],current[9],current[10]
 return reply[1]
end}




