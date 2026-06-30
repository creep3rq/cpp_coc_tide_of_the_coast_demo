#include<iostream>
#include<vector>
#include<string>
#include<random>
#include<conio.h>
#include<algorithm>
#include<cstdlib>

using namespace std;
random_device rd;
mt19937 gen(rd());

int r(int a,int b){uniform_int_distribution<>dis(a,b);return dis(gen);}

enum class CheckResult{Fumble=0,Fail=1,Success=2,Hard=3,Extreme=4};
string checkStr(CheckResult cr){
	switch(cr){
	case CheckResult::Fumble:return"大失败";
	case CheckResult::Fail:return"失败";
	case CheckResult::Success:return"成功";
	case CheckResult::Hard:return"困难成功";
	case CheckResult::Extreme:return"极难成功";
	}
	return"?";
}

int roll1d100(){return r(1,100);}

// 掷三个六面骰乘5
int roll3d6x5(){
	int sum=0;
	for(int i=0;i<3;i++)sum+=r(1,6);
	return sum*5;
}

// 掷两个六面骰加6再乘5，下限比3D6高
int roll2d6p6x5(){
	int sum=0;
	for(int i=0;i<2;i++)sum+=r(1,6);
	return (sum+6)*5;
}

int g_lastRoll=0,g_lastSkill=0;

CheckResult skillCheck(int skillValue){
	if(skillValue<=0)return CheckResult::Fail; // 没技能就老老实实失败
	int roll=roll1d100();
	g_lastRoll=roll;g_lastSkill=skillValue; // 记下最近一次检定结果，showCheckResult会用到
	if(roll>=96)return CheckResult::Fumble;
	if(roll<=skillValue/4)return CheckResult::Extreme;
	if(roll<=skillValue/2)return CheckResult::Hard;
	if(roll<=skillValue)return CheckResult::Success;
	return CheckResult::Fail;
}

void waitForKey(char key='R'){
	char c;
	while(1){c=_getch();if(c==key||c==(key+32))break;}
}

void showCheckResult(CheckResult cr){
	cout<<"  roll="<<g_lastRoll<<" skill="<<g_lastSkill;
	if(cr>=CheckResult::Success)cout<<" ≤"<<g_lastSkill;
	if(cr>=CheckResult::Hard)cout<<" ≤"<<g_lastSkill/2;
	if(cr>=CheckResult::Extreme)cout<<" ≤"<<g_lastSkill/4;
	cout<<" → "<<checkStr(cr)<<endl;
}

class Character{

protected:
	string name;
	int hp,maxHp;
	// COC调查员属性，3D6起手
	int str; // 力量
	int con; // 体质
	int siz; // 体型 这个是2D6+6再乘5
	int dex; // 敏捷
	int meleeAtk;
	int defense;

public:
	Character(string n="Unknown",int s=50,int c=50,int sz=50,int d=50,int atk=2,int def=0)
		:name(n),str(s),con(c),siz(sz),dex(d),meleeAtk(atk),defense(def){
		maxHp=(con+siz)/10; // HP按CON+SIZ算，不写死数值
		hp=maxHp;
	}

	virtual~Character(){}

	virtual void showStatus()const{
		cout<<name<<" HP:"<<hp<<"/"<<maxHp
			<<" STR:"<<str
			<<" CON:"<<con
			<<" SIZ:"<<siz
			<<" DEX:"<<dex
			<<" ATK:"<<meleeAtk
			<<" DEF:"<<defense<<endl;
	}

	virtual void showBrief()const{
		cout<<name<<" HP:"<<hp<<"/"<<maxHp<<" DEX:"<<dex<<endl;
	}

	void takeDamage(int dmg){
		int actual=dmg-defense;
		if(actual<1)actual=1;
		hp-=actual;
		if(hp<0)hp=0;
	}

	void heal(int amount){hp+=amount;if(hp>maxHp)hp=maxHp;}

	bool isAlive()const{return hp>0;}

	int getHp()const{return hp;}
	int getMaxHp()const{return maxHp;}
	int getStr()const{return str;}
	int getCon()const{return con;}
	int getSiz()const{return siz;}
	int getDex()const{return dex;}
	int getAgility()const{return dex;} // 兼容旧接口
	int getMeleeAtk()const{return meleeAtk;}
	int getDefense()const{return defense;}


	struct Snapshot{
		string name;int hp,maxHp,str,con,siz,dex,meleeAtk,defense;
	};

	Snapshot save()const{return{name,hp,maxHp,str,con,siz,dex,meleeAtk,defense};}

	void load(const Snapshot& s){
		name=s.name;hp=s.hp;maxHp=s.maxHp;
		str=s.str;con=s.con;siz=s.siz;dex=s.dex;
		meleeAtk=s.meleeAtk;defense=s.defense;
	}
};

// 玩家类，从Character那边继承基础属性
// 自己多了九项技能和一堆道具，还有掉san的机制
class Player:public Character{

private:
	int sanity;
	int gold;
	int edu;
	int intel;
	int scouting;
	int listening;
	int persuasion;
	int firstAid;
	int dodge;
	int psychology;
	int swordsmanship;
	int shooting;
	int stealth;

	int bandage;
	int bread;
	int gunpowder;
	int smokeBomb;
	int bullets;
	int maxBullets;

	string weaponName;
	string weaponDice;

public:
	Player():Character("冒险者",roll3d6x5(),roll3d6x5(),roll2d6p6x5(),roll3d6x5(),2,1){
		sanity=60;gold=300; // 出门带三百金币
		edu=roll3d6x5();intel=roll3d6x5();
		dodge=dex/2;
		scouting=0;listening=0;persuasion=0;
		firstAid=20;psychology=0;
		swordsmanship=0;shooting=0;stealth=0;
		bandage=0;bread=0;
		gunpowder=0;smokeBomb=0;
		bullets=12;maxBullets=9;
		weaponName="游侠剑";weaponDice="1d5";
	}

	int getEdu()const{return edu;}
	int getIntel()const{return intel;}

	void showStatus()const override{
		Character::showStatus();
		cout<<"  SAN:"<<sanity<<" 金币:"<<gold<<" "<<weaponName<<"("<<weaponDice<<")"<<endl;
	}

	int getScouting()const{return scouting;}
	int getListening()const{return listening;}
	int getPersuasion()const{return persuasion;}
	int getFirstAid()const{return firstAid;}
	int getDodge()const{return dodge;}
	int getPsychology()const{return psychology;}
	int getSwordsmanship()const{return swordsmanship;}
	int getShooting()const{return shooting;}
	int getStealth()const{return stealth;}
	int getGold()const{return gold;}
	int getBandage()const{return bandage;}
	int getBread()const{return bread;}
	int getSmokeBomb()const{return smokeBomb;}
	int getBullets()const{return bullets;}

	void setScouting(int v){scouting=v;}
	void setListening(int v){listening=v;}
	void setPersuasion(int v){persuasion=v;}
	void setFirstAid(int v){firstAid=v;}
	void setDodge(int v){dodge=v;}
	void setPsychology(int v){psychology=v;}
	void setSwordsmanship(int v){swordsmanship=v;}
	void setShooting(int v){shooting=v;}
	void setStealth(int v){stealth=v;}

	bool spendGold(int g){if(gold>=g){gold-=g;return true;}return false;}
	void loseSanity(int s){sanity-=s;if(sanity<0)sanity=0;}
	void recoverSanity(int s){sanity+=s;if(sanity>99)sanity=99;}


	// san检定，看见不该看的就扣
	bool sanCheck(int loss){
		int roll=roll1d100();
		cout<<"  roll="<<roll<<" SAN="<<sanity;
		if(roll<=sanity){
			sanity=max(0,sanity-1);
			cout<<" → 通过(SAN-1)"<<endl;
			return true;
		}
		sanity=max(0,sanity-loss);
		cout<<" → 失败(SAN-"<<loss<<")"<<endl;
		return false;
	}

	int meleeAttack(){return meleeAtk+r(1,5);}

	int gunAttack(){
		if(bullets<3){cout<<"弹药不足!"<<endl;return 0;}
		bullets-=3;
		int dmg=3;
		for(int i=0;i<3;i++)dmg+=r(1,3);
		return dmg;
	}

	void reload(){
		if(gunpowder<=0){cout<<"没有火药!"<<endl;return;}
		int need=maxBullets-bullets;
		int load=min(need,gunpowder*3);
		bullets+=load;
		gunpowder-=(load+2)/3;
		cout<<"装填"<<load<<"发(火药"<<gunpowder<<"组,子弹"<<bullets<<"/"<<maxBullets<<")"<<endl;
	}

	bool useBandage(){if(bandage>0){bandage--;heal(3);return true;}return false;}
	bool useBread(){if(bread>0){bread--;return true;}return false;}
	bool useSmokeBomb(){
		if(smokeBomb>0){smokeBomb--;cout<<"你丢了烟雾弹!敌人命中下降!"<<endl;return true;}
		return false;
	}

	int dodgeRoll(){return dodge;}

	void showSkills()const{
		cout<<"侦察:"<<scouting<<" 聆听:"<<listening<<" 话术:"<<persuasion;
		cout<<" 急救:"<<firstAid<<" 闪避:"<<dodge<<" 心理:"<<psychology<<endl;
		cout<<"剑术:"<<swordsmanship<<" 射击:"<<shooting<<" 潜行:"<<stealth<<endl;
	}

	void showInventory()const{
		cout<<"金币:"<<gold<<" 武器:"<<weaponName<<"("<<weaponDice<<")"<<endl;
		cout<<"绷带:"<<bandage<<" 面包:"<<bread;
		cout<<" 火药:"<<gunpowder<<"组 子弹:"<<bullets<<"/"<<maxBullets<<endl;
		cout<<"烟雾弹:"<<smokeBomb<<endl;
	}
};

// 所有能对话的NPC都走这个基类
// 话术DC和四级对话树是核心机制
class NPC:public Character{

protected:
	int persuasionDC;
	string failText,successText,hardSuccessText,extremeSuccessText;

public:
	NPC(string n,int s,int c,int sz,int d,int atk,int def,int pdc=50)
		:Character(n,s,c,sz,d,atk,def),persuasionDC(pdc){}

	virtual~NPC(){} // 虚析构，老规矩

	void setDialogue(string ft,string st,string ht="",string et=""){
		failText=ft;successText=st;hardSuccessText=ht;extremeSuccessText=et;
	}


	// 话术检定，每个NPC有自己的DC
	virtual CheckResult tryPersuasion(int playerPersuasion){
		int es=playerPersuasion-persuasionDC+50;
		if(es<5)es=5;if(es>95)es=95;
		CheckResult cr=skillCheck(es);
		cout<<"  roll="<<g_lastRoll<<" skill="<<es;
		cout<<" → "<<checkStr(cr)<<endl;
		showPersuasionResult(cr);
		return cr;
	}

	virtual void showPersuasionResult(CheckResult cr){
		switch(cr){
		case CheckResult::Fumble:case CheckResult::Fail:
			cout<<"["<<name<<"] "<<failText<<endl;break;
		case CheckResult::Success:
			cout<<"["<<name<<"] "<<successText<<endl;break;
		case CheckResult::Hard:
			cout<<"["<<name<<"] "<<(hardSuccessText.empty()?successText:hardSuccessText)<<endl;break;
		case CheckResult::Extreme:
			cout<<"["<<name<<"] "<<(extremeSuccessText.empty()?(hardSuccessText.empty()?successText:hardSuccessText):extremeSuccessText)<<endl;break;
		}
	}
};


// 敌人不需要复杂对话，能打架就行
class Enemy:public Character{

private:
	int atkDice;

public:
	Enemy(string n="怪物",int s=50,int c=65,int sz=75,int d=50,int atk=1,int def=0,int dice=3)
		:Character(n,s,c,sz,d,atk,def),atkDice(dice){}

	int attackAction(){return meleeAtk+r(1,atkDice);}

	int selectTarget(int numTargets){return r(0,numTargets-1);}
};


class SoldierNPC:public NPC{
public:
	SoldierNPC():NPC("士兵",60,50,50,50,3,1,60){
		setDialogue(
			"无可奉告!他们警惕地看了你一眼，快步走开。",
			"他们低声谈论着，对告示指指点点。你从他们的语速中听出了焦虑。",
			"临走前意味深长地说「如果你想活，忘了这件事」。",
			"「这件事很可能是海里的怪物干的。」压低声音说完，迅速离开。"
		);
	}
};

class PoorNPC:public NPC{
public:
	PoorNPC():NPC("穷人",40,35,40,40,1,0,30){
		setDialogue(
			"「我觉得这事有蹊跷。小子，你还是尽量远离为妙。」",
			"「拾荒者看到了死状惨烈的护卫遗体，有惊人的撕裂伤口。」",
			"「现场还有令人作呕的鱼腥气味…奇怪，怎么会有鱼腥味？」",
			"「我见过很多惨死的人，可那些士兵还是把我吓了一跳。」"
		);
	}
};

class RangerNPC:public NPC{
public:
	RangerNPC():NPC("游侠",60,55,65,70,5,2,50){
		setDialogue(
			"「勇士，虽然我很想帮你，但恐怕这不是人类能解决的事情。」",
			"游侠静静地站着，什么也没说。",
			"「这背后有被这个国家隐藏的秘密。」",
			"「…Dagon…」你隐约听到一个陌生的词。"
		);
	}
};


class InnkeeperNPC:public NPC{
public:
	InnkeeperNPC():NPC("旅店老板",40,40,50,30,0,0,40){
		setDialogue(
			"「我劝你不要去。改变不了什么，还会搭上自己的性命。」",
			"老板叹了口气，把钥匙推给你。「好吧…」",
			"「那个村庄的事情…不该有人去碰。」",
			"「我曾见过从那里逃出来的人——他已经不像个人了。」"
		);
	}
};

class TravelerBNPC:public NPC{
private:
	bool recruited;
public:
	TravelerBNPC():NPC("旅客B(商人)",45,45,55,75,2,0,30),recruited(false){
		setDialogue(
			"「你会给我什么报酬？没好处的事我不干。」",
			"提到赏金后他眼睛亮了。「好，我跟定你了。」",
			"「再加点？…行，我很期待看到你的诚意。」",
			"「好好好！只要能挣钱，去哪都行！」"
		);
	}

	void recruit(){recruited=true;}

	string scoutResult()const{return"你注意到他缝缝补补的衣服——此人缺钱。";}
	string psychResult()const{return"你看出来这是一个极其要面子、没有责任感和贪财的人。也许他可以在冒险里帮上忙？";}
};

class TravelerANPC:public NPC{
private:
	bool recruited;
	bool princessMentioned;
public:
	TravelerANPC():NPC("旅客A(骑士)",65,60,70,60,5,2,60),recruited(false),princessMentioned(false){
		setDialogue(
			"他沉默地盯着你，手按在剑柄上。「我不认识你。请离开。」",
			"「你说什么？公主被绑架了？」他的表情终于有了变化。",
			"「那个对人民很友善的公主…我竟不知此事。我跟你走。」",
			"「公主殿下有难，身为前国王亲卫，岂能坐视不理！」"
		);
	}

	void recruit(){recruited=true;}
	void mentionPrincess(){princessMentioned=true;}

	string scoutResult()const{return"你注意到他手上的剑是皇家骑士才有的佩剑。";}
	string psychResult()const{return"他很冷静，似乎对前面村庄的异常毫无了解。此人久经沙场。";}

	// 必须先提公主，否则话术直接失败
	CheckResult tryPersuasion(int playerPersuasion)override{
		if(!princessMentioned){
			cout<<"["<<name<<"] 他完全不认识你，说这些有什么用？也许你需要先提到什么…"<<endl;
			return CheckResult::Fail;
		}
		return NPC::tryPersuasion(playerPersuasion);
	}
};


void act1NoticeBoard(Player& player){
	cout<<"========================================"<<endl;
	cout<<"          第一幕：告示牌"<<endl;
	cout<<"========================================"<<endl;

	SoldierNPC soldiers;
	PoorNPC poor;
	RangerNPC ranger;

	int turns=2;
	while(turns>0){
		cout<<"\n--- 剩余行动次数: "<<turns<<" ---"<<endl;
		cout<<"[1]士兵 [2]穷人 [3]游侠 [4]侦察环境 [5]状态 [0]离开\n> ";
		int c;cin>>c;
		if(c==0)break;
		if(c==5){player.showSkills();continue;}

		switch(c){
		case 1:{
			cout<<"[1]话术("<<player.getPersuasion()<<"%) [2]聆听("<<player.getListening()<<"%)\n> ";
			int a;cin>>a;
			if(a==1){showCheckResult(soldiers.tryPersuasion(player.getPersuasion()));turns--;}
			else if(a==2){
				CheckResult cr=skillCheck(player.getListening());
				if(cr>=CheckResult::Success){
					cout<<"[士兵] 他们低声谈论着，你从语速中听出了焦虑。";
					if(cr>=CheckResult::Extreme)cout<<"「…不是人类…」";
					cout<<endl;
				}else{cout<<"[士兵] 环境太吵，什么也没听见。"<<endl;}
				showCheckResult(cr);turns--;
			}else{cout<<"无效。"<<endl;}
			break;
		}
		case 2:{
			cout<<"[1]话术("<<player.getPersuasion()<<"%) [2]聆听("<<player.getListening()<<"%)\n> ";
			int a;cin>>a;
			if(a==1){showCheckResult(poor.tryPersuasion(player.getPersuasion()));turns--;}
			else if(a==2){
				CheckResult cr=skillCheck(player.getListening());
				if(cr>=CheckResult::Success){
					cout<<"[穷人] 「拾荒者看到了护卫遗体，有惊人的撕裂伤口。」";
					if(cr>=CheckResult::Hard)cout<<"「还有令人作呕的鱼腥气味…」";
					cout<<endl;
				}else{cout<<"[穷人] 说话声音太小，什么也没听见。"<<endl;}
				showCheckResult(cr);turns--;
			}else{cout<<"无效。"<<endl;}
			break;
		}
		case 3:{
			cout<<"[1]话术("<<player.getPersuasion()<<"%) [2]聆听("<<player.getListening()<<"%)\n> ";
			int a;cin>>a;
			if(a==1){showCheckResult(ranger.tryPersuasion(player.getPersuasion()));turns--;}
			else if(a==2){
				CheckResult cr=skillCheck(player.getListening());
				if(cr>=CheckResult::Success){
					cout<<"[游侠] 静静地站着。";
					if(cr>=CheckResult::Hard)cout<<"「…Dagon…」";
					cout<<endl;
				}else{cout<<"[游侠] 一动不动，什么也没听到。"<<endl;}
				showCheckResult(cr);turns--;
			}else{cout<<"无效。"<<endl;}
			break;
		}
		case 4:{
			cout<<"你环顾四周…"<<endl;
			CheckResult cr=skillCheck(player.getScouting());
			if(cr>=CheckResult::Success){
				cout<<"小贩们低声交谈，指了指海边，用手指比划着古怪的符号，再双手合十。";
				if(cr>=CheckResult::Hard)cout<<"「…Dagon…」你听见低语中出现了陌生的名字。";
				cout<<endl;
			}else{cout<<"告示牌前人太多，什么也看不清。"<<endl;}
			showCheckResult(cr);turns--;
			break;
		}
		}
	}

	cout<<"\n--- 打听了一点消息后，你离开了告示牌 ---"<<endl;
	waitForKey();
}

void act6Inn(Player& player,vector<Character::Snapshot>& allies){
	cout<<"========================================"<<endl;
	cout<<"          第六幕：旅馆"<<endl;
	cout<<"========================================"<<endl;
	cout<<"\n夜深了。你打算在路上的旅馆休整一下，顺便碰碰运气，看下能不能打听到什么消息，或者找到愿意和你一同去的同伴。[R]"<<endl;
	waitForKey();

	cout<<"\n旅馆里，温暖的火光摇曳，整个大厅看起来十分安全。有旅人在聊无关紧要的小事、喝着啤酒。"<<endl;

	InnkeeperNPC innkeeper;
	TravelerBNPC travelerB;
	TravelerANPC travelerA;

	cout<<"\n--- 旅店老板 ---"<<endl;
	cout<<"你告诉旅店老板需要一个房间。费用30金币(你有"<<player.getGold()<<"金币)。"<<endl;
	cout<<"[1]付钱 [2]说服(说你是去拯救公主的)\n> ";
	int c;cin>>c;
	if(c==2){
		CheckResult cr=skillCheck(player.getPersuasion());
		showCheckResult(cr);
		if(cr>=CheckResult::Success){
			cout<<"老板无声地盯着你，没有说话，最后叹了一口气，把钥匙给你。"<<endl;
		}else{
			cout<<"老板摇了摇头。「不管你是谁，30金币。」"<<endl;
			player.spendGold(30);
		}
		showCheckResult(cr);
	}else{
		if(player.spendGold(30))cout<<"你付了30金币，拿到了钥匙。"<<endl;
		else{cout<<"金币不够!你掏空了口袋…老板叹了口气，把钥匙给了你。"<<endl;}
	}

	cout<<"\n老板看了看你。「你该不会是打算去那个海边村庄吧？」"<<endl;
	cout<<"[1]询问 [2]话术\n> ";
	cin>>c;
	if(c==1){
		cout<<"老板面露警惕。「我劝你不要去。改变不了什么，还会搭上自己的性命。」"<<endl;
		cout<<"他顿了顿：「你和那位旅客B合住一间吧，省钱。」"<<endl;
	}else{
		showCheckResult(innkeeper.tryPersuasion(player.getPersuasion()));
	}

	int freeTurns=5;
	bool bRecruited=false,aRecruited=false;

	while(freeTurns>0){
		cout<<"\n--- 自由行动 (剩余"<<freeTurns<<"次) ---"<<endl;
		cout<<"[1]旅客B(商人) [2]旅客A(骑士) [3]老板 [4]吃点东西 [5]查看状态 [0]睡觉\n> ";
		cin>>c;
		if(c==0)break;
		if(c==5){player.showSkills();player.showInventory();continue;}

		switch(c){
		case 1:{
			if(bRecruited){cout<<"旅客B已经在你的队伍中了。"<<endl;break;}
			cout<<"\n--- 旅客B(商人) ---"<<endl;
			cout<<"一个穿着破旧的人在角落里喝着啤酒，看到你过来，警惕地打量着你。"<<endl;
			cout<<"[1]侦察 [2]话术 [3]心理 [4]给30金币直接招募\n> ";
			int a;cin>>a;
			if(a==1){
				cout<<travelerB.scoutResult()<<endl;
			}else if(a==2){
				cout<<"你对他说了公主的赏金…"<<endl;
				CheckResult cr=travelerB.tryPersuasion(player.getPersuasion());
				if(cr>=CheckResult::Success){
					travelerB.recruit();bRecruited=true;
					allies.push_back(travelerB.save());
					cout<<"旅客B加入了队伍!"<<endl;
				}
				showCheckResult(cr);
			}else if(a==3){
				cout<<travelerB.psychResult()<<endl;
			}else if(a==4){
				if(player.spendGold(30)){
					travelerB.recruit();bRecruited=true;
					allies.push_back(travelerB.save());
					cout<<"旅客B高兴地收下金币，加入了队伍!"<<endl;
				}else{cout<<"金币不够。"<<endl;}
			}
			freeTurns--;
			break;
		}
		case 2:{
			if(aRecruited){cout<<"旅客A已经在你的队伍中了。"<<endl;break;}
			cout<<"\n--- 旅客A(骑士) ---"<<endl;
			cout<<"一个沉默寡言的人坐在角落，穿着斑驳的铠甲，手上全是伤痕。"<<endl;
			cout<<"[1]侦察 [2]话术 [3]心理 [4]提到公主\n> ";
			int a;cin>>a;
			if(a==1){
				cout<<travelerA.scoutResult()<<endl;
			}else if(a==2){
				CheckResult cr=travelerA.tryPersuasion(player.getPersuasion());
				if(cr>=CheckResult::Success){
					travelerA.recruit();aRecruited=true;
					allies.push_back(travelerA.save());
					cout<<"旅客A(前国王亲卫)加入了队伍!"<<endl;
				}
				showCheckResult(cr);
			}else if(a==3){
				cout<<travelerA.psychResult()<<endl;
			}else if(a==4){
				travelerA.mentionPrincess();
				cout<<"你提到了公主被绑架的事。旅客A的表情终于有了变化。"<<endl;
				cout<<"现在可以尝试说服他了。"<<endl;
			}
			freeTurns--;
			break;
		}
		case 3:{
			cout<<"\n--- 旅店老板 ---"<<endl;
			cout<<"[1]询问村庄 [2]话术\n> ";
			int a;cin>>a;
			if(a==1){
				cout<<"老板摇头。「我只知道那个村庄一到晚上就不对劲。别去。」"<<endl;
			}else{
				showCheckResult(innkeeper.tryPersuasion(player.getPersuasion()));
			}
			freeTurns--;
			break;
		}
		case 4:{
			cout<<"[1]随身面包("<<player.getBread()<<") [2]花30买烤肉\n> ";
			int a;cin>>a;
			if(a==1){
				if(player.useBread())cout<<"你吃了面包，肚子饱了。"<<endl;
				else cout<<"没有面包。试试买烤肉吧。"<<endl;
			}else if(a==2){
				if(player.spendGold(30))cout<<"你买了一份烤兽肉，吃得很饱。"<<endl;
				else cout<<"金币不够。"<<endl;
			}
			freeTurns--;
			break;
		}
		default:cout<<"无效。"<<endl;
		}
	}

	cout<<"\n你爬上床，闭上眼…"<<endl;
	if(player.getBread()>0||player.getGold()>=30){
		cout<<"一夜好觉。SAN回复。"<<endl;
		player.recoverSanity(5);
		cout<<"第二天早上你神清气爽，攻击额外造成1d3奖励。"<<endl;
	}else{
		cout<<"半夜你因为饥饿醒来，看见远处的海边村庄隐约透出蓝色的光。你的心一紧。"<<endl;
		cout<<"傍晚的湿气和海水味道格外浓重，你努力入睡…"<<endl;
		player.loseSanity(3);
	}

	cout<<"\n第二天早上，你离开了旅店。"<<endl;
	if(!allies.empty()){
		cout<<"队伍: ";
		for(auto& a:allies)cout<<a.name<<" ";
		cout<<endl;
	}
	waitForKey();
}

void act10Night(Player& player,vector<Character::Snapshot>& allies){
	cout<<"========================================"<<endl;
	cout<<"          第十幕：海岸之夜"<<endl;
	cout<<"========================================"<<endl;

	cout<<"\n夜晚降临。海水慢慢涨潮，你也越来越紧张。"<<endl;
	cout<<"突然！你听到远处传来尖叫——那是公主的声音！[R]"<<endl;
	waitForKey();

	cout<<"\n村子方向，几个戴兜帽的人影在慢慢走向沙滩。尖叫声越来越近，伴随着某种古怪、粘腻的歌声。"<<endl;
	cout<<"果然！这些家伙就是凶手！一阵狂喜涌上心头：太好了，公主还活着！[R]"<<endl;
	waitForKey();

	int enemyCount;
	cout<<"\n选择行动：[1]在远处等待时机 [2]直接冲上去\n> ";
	int c;cin>>c;
	if(c==1){
		enemyCount=4;
		cout<<"你在远处等待。等抵达时公主已被绑上高台。现场有4个敌人。"<<endl;
	}else{
		enemyCount=3;
		cout<<"你直接冲了上去!慌乱中他们放下了公主。公主躲到你身后。"<<endl;
		cout<<"现场有3个敌人。"<<endl;
	}

	cout<<"\n空气中弥漫着浓重的海水味。你拔出武器，指着那几个邪教徒。"<<endl;
	cout<<"他们一言不发，摘下了兜帽——兜帽之下已经不是人类的脸了。[R]"<<endl;
	waitForKey();

	cout<<"\n皮肤呈现出不健康的、湿漉漉的苍白，额头布满淡青色网状纹路。"<<endl;
	cout<<"最令人不安的是眼睛——眼白泛着浑浊的珍珠母贝般的虹彩，瞳孔拉长成竖立的椭圆。[R]"<<endl;
	waitForKey();

	player.sanCheck(r(1,3));

	// 按选择的数量创建邪教徒
	vector<Enemy> enemies;
	for(int i=0;i<enemyCount;i++){
		enemies.emplace_back("邪教徒",50,65,75,50,1,1,3);
	}

	vector<Character::Snapshot> allyStates=allies;

	cout<<"\n====== 战斗开始! ======"<<endl;
	cout<<"敌人: "<<enemyCount<<"个邪教徒(HP20 鱼叉1d3)"<<endl;
	cout<<"队友: "<<allyStates.size()<<"人"<<endl;
	cout<<endl;

	bool smokeActive=false;
	int smokeTurns=0;

	// 双方都还有人活着就继续打下去
	while(player.isAlive()&&!enemies.empty()){
		cout<<"--------"<<endl;
		cout<<"你: HP"<<player.getHp()<<"/"<<player.getMaxHp()<<" 子弹"<<player.getBullets()<<"/9 ";
		if(smokeActive)cout<<"[烟雾]";
		cout<<endl;
		for(int i=0;i<(int)enemies.size();i++){
			cout<<"敌"<<(i+1)<<": HP"<<enemies[i].getHp()<<"/20 ";
		}
		cout<<endl;
		for(int i=0;i<(int)allyStates.size();i++){
			cout<<allyStates[i].name<<": HP"<<allyStates[i].hp<<"/"<<allyStates[i].maxHp<<" ";
		}
		cout<<endl;

		cout<<"\n[1]近战 [2]火枪(3发) [3]闪避 [4]绷带("<<player.getBandage()<<")";
		cout<<" [5]烟雾弹("<<player.getSmokeBomb()<<") [6]装填\n> ";
		int act;cin>>act;

		if(act==1){
			if(enemies.empty())break;
			cout<<"选择目标(1-"<<enemies.size()<<"): ";
			int t;cin>>t;
			if(t<1||t>(int)enemies.size())t=1;
			int dmg=player.meleeAttack();
			if(player.getBread()>0||player.getGold()>=30)dmg+=r(1,3);
			int missChance=smokeActive?20:0;
			if(r(1,100)<=missChance){cout<<"烟雾中你砍空了!"<<endl;}
			else{enemies[t-1].takeDamage(dmg);cout<<"造成"<<dmg<<"点伤害!"<<endl;}
		}else if(act==2){
			if(enemies.empty())break;
			cout<<"选择目标(1-"<<enemies.size()<<"): ";
			int t;cin>>t;
			if(t<1||t>(int)enemies.size())t=1;
			int dmg=player.gunAttack();
			if(dmg>0){
				int missChance=smokeActive?20:0;
				if(r(1,100)<=missChance){cout<<"烟雾中打偏了!"<<endl;}
				else{enemies[t-1].takeDamage(dmg);cout<<"造成"<<dmg<<"点伤害!"<<endl;}
			}
		}else if(act==3){
			CheckResult cr=skillCheck(player.dodgeRoll());
			showCheckResult(cr);
			if(cr>=CheckResult::Success)cout<<"你做好了闪避准备!本回合敌人命中率减半。"<<endl;
			else cout<<"你没能调整好姿势。"<<endl;
		}else if(act==4){
			if(player.useBandage())cout<<"使用绷带，回复3HP!"<<endl;
			else cout<<"没有绷带!"<<endl;
		}else if(act==5){
			if(player.useSmokeBomb()){smokeActive=true;smokeTurns=3;}
		}else if(act==6){
			player.reload();
		}

		for(int i=0;i<(int)allyStates.size();i++){
			if(allyStates[i].hp<=0)continue;
			if(enemies.empty())break;
			if(allyStates[i].hp<=allyStates[i].maxHp/2&&r(1,100)<=50){
				int healAmt=r(1,4);
				allyStates[i].hp=min(allyStates[i].hp+healAmt,allyStates[i].maxHp);
				cout<<allyStates[i].name<<"使用急救!回复"<<healAmt<<"HP。"<<endl;
			}else{
				int t=r(0,(int)enemies.size()-1);
				int dmg=allyStates[i].meleeAtk+r(1,5);
				if(smokeActive&&r(1,100)<=20){cout<<allyStates[i].name<<"在烟雾中砍空了!"<<endl;}
				else{enemies[t].takeDamage(dmg);cout<<allyStates[i].name<<"攻击敌"<<(t+1)<<","<<dmg<<"伤害!"<<endl;}
			}
		}

		// 清理死亡敌人
		for(int i=(int)enemies.size()-1;i>=0;i--){
			if(!enemies[i].isAlive()){
				cout<<"敌"<<(i+1)<<"倒下了!"<<endl;
				enemies.erase(enemies.begin()+i);
			}
		}

		// 烟雾弹倒计时
		if(smokeActive){smokeTurns--;if(smokeTurns<=0){smokeActive=false;cout<<"烟雾散去了。"<<endl;}}

		if(enemies.empty())break;

		for(auto& en:enemies){
			if(!en.isAlive())continue;
			int numTargets=1+(int)allyStates.size();
			int tar=en.selectTarget(numTargets);
			int dmg=en.attackAction();
			if(tar==0){
				player.takeDamage(dmg);
				cout<<"邪教徒攻击你,造成"<<dmg<<"伤害!(HP"<<player.getHp()<<")"<<endl;
			}else{
				int ai=tar-1;
				if(ai<(int)allyStates.size()&&allyStates[ai].hp>0){
					allyStates[ai].hp-=dmg;
					if(allyStates[ai].hp<0)allyStates[ai].hp=0;
					cout<<"邪教徒攻击"<<allyStates[ai].name<<","<<dmg<<"伤害!(HP"<<allyStates[ai].hp<<")"<<endl;
				}
			}
		}

		for(int i=(int)allyStates.size()-1;i>=0;i--){
			if(allyStates[i].hp<=0){
				cout<<allyStates[i].name<<"倒下了!"<<endl;
				cout<<"你立刻施以急救…"<<endl;
				CheckResult cr=skillCheck(player.getFirstAid());
				showCheckResult(cr);
				if(cr>=CheckResult::Success){
					allyStates[i].hp=1;
					cout<<allyStates[i].name<<"被救回来了!(HP1)"<<endl;
				}else{
					cout<<allyStates[i].name<<"没能救回来…"<<endl;
					allyStates.erase(allyStates.begin()+i);
				}
			}
		}

		if(!player.isAlive()){
			cout<<"\n你倒下了…一切陷入黑暗。"<<endl;
			waitForKey();
			return;
		}
	}

	if(enemies.empty()){
		cout<<"\n====== 战斗胜利! ======"<<endl;
	}else{
		cout<<"\n====== 战斗失败… ======"<<endl;
		waitForKey();
		return;
	}

	cout<<"\n一切归入寂静。你隐约听到村里传来骚动——但那些人看到几位倒地的'使者'，纷纷不敢靠近。"<<endl;
	cout<<"就在你准备离开之时——背后的海水突然传来巨响![R]"<<endl;
	waitForKey();

	cout<<"\n海水像有生命一样开始翻涌，似乎在表现它的不满。那股不可名状的未知力量使你发自内心感到恐怖。[R]"<<endl;
	waitForKey();

	player.sanCheck(r(1,3));

	cout<<"\n你带着公主拼命逃离!过[敏捷/潜行]检定…"<<endl;
	cout<<"[1]敏捷("<<player.getAgility()<<"%) [2]潜行("<<player.getStealth()<<"%)\n> ";
	cin>>c;

	int skillVal=(c==1)?player.getAgility():player.getStealth();
	CheckResult cr=skillCheck(skillVal);
	showCheckResult(cr);

	if(cr>=CheckResult::Success){
		cout<<"\n你带着公主成功逃脱了!背后是大海的愤怒——它吞噬了整个村庄。"<<endl;
		cout<<"一切都归入平静…"<<endl;
		cout<<"\n你领着公主回到王宫，获得了丰厚的赏金。"<<endl;
		cout<<"公主安全归来，国王喜极而泣。"<<endl;
	}else{
		cout<<"\n不可名状的海水如触手一般缠绕了你，融入你的皮肤。"<<endl;
		cout<<"那一瞬间，你与祂精神相通。你看见了……"<<endl;
		cout<<"然后，你被吞噬，彻底地从这个世界抹除。"<<endl;
		cout<<"\n一切归入寂静。公主回去了，没人知道你的故事。"<<endl;
		cout<<"你的存在——彻底被消失了。"<<endl;
	}

	waitForKey();
}

void prologue(){
	cout<<"教堂的穹顶之下、嘈杂的集市里。这几天是旅行商人到镇的日子，道路的左右摆满了各种古怪的药水，泛着寒光的武器，可疑的食物还有一些叫不出名字的动物残片。[R]"<<endl;
	waitForKey();

	cout<<"\n喧哗的人群从你身边挤过。可是，他们的目标居然不是这些稀奇的货物。士兵、游侠、农民、乞丐，全都聚集到了布告版前，就连那些无精打采的商贩都忍不住眼望向这个方向。[R]"<<endl;
	waitForKey();

	cout<<"\n有些感兴趣，你朝着这个方向走去。哐当、哐当，你浑身的轻铠随着你的步伐发出规律的响动。边上的人都忍不住给你让道，也许是被你腰间的铁剑和自改装火枪震撼，也许只是单纯想看看你会不会做出什么惊人之举。[R]"<<endl;
	waitForKey();

	cout<<"\n你来到了布告板之前。半个版面都被一张巨大的海报盖住——公主失踪！边上是一张巨大的公主头像海报，配着一张可以说得上是可怖的城堡大门前的死亡惨状。[R]"<<endl;
	waitForKey();

	cout<<"\n你心中狂喜。看来终于接到一个有意义的活了。[R]"<<endl;
	waitForKey();
}

int main(){
	system("chcp 65001 > nul");

	cout<<"你的名字是：";
	string playerName;
	getline(cin,playerName);

	Player player;

	prologue();

	cout<<"========================================"<<endl;
	cout<<"      你的调查员属性 (COC 7th)"<<endl;
	cout<<"========================================"<<endl;
	player.showStatus();
	cout<<endl;
	cout<<"力量(STR):"<<player.getStr()<<" (3D6×5)  体质(CON):"<<player.getCon()<<" (3D6×5)"<<endl;
	cout<<"体型(SIZ):"<<player.getSiz()<<" ((2D6+6)×5)  敏捷(DEX):"<<player.getDex()<<" (3D6×5)"<<endl;
	cout<<"教育(EDU):"<<player.getEdu()<<" (3D6×5)  智力(INT):"<<player.getIntel()<<" (3D6×5)"<<endl;
	cout<<"生命值(HP):"<<player.getMaxHp()<<" (=(CON+SIZ)/10="<<(player.getCon()+player.getSiz())/10<<")"<<endl;

	int totalPoints=player.getEdu()*4+player.getIntel()*2;
	cout<<"\n可用技能点数: EDU×4+INT×2 = "<<player.getEdu()<<"×4+"<<player.getIntel()<<"×2 = "<<totalPoints<<endl;

	cout<<"\n[R]继续...";
	waitForKey();

	cout<<"========================================"<<endl;
	cout<<"      技能点数分配 (每项上限90)"<<endl;
	cout<<"========================================"<<endl;
	cout<<"总点数: "<<totalPoints<<" (EDU×4+INT×2)"<<endl;
	cout<<"技能: 侦察 聆听 说服 急救(基础20) 闪避(基础DEX/2)"<<endl;
	cout<<"      心理学 剑术 射击 潜行"<<endl;
	cout<<"规则: 每项不可超过90，急救可补充，闪避可补充。"<<endl;
	cout<<endl;

	player.showSkills();

	int points=totalPoints;
	while(points>0){
		player.showSkills();
		cout<<"\n剩余点数: "<<points<<endl;
		cout<<"[1]侦察("<<player.getScouting()<<"/90) [2]聆听("<<player.getListening()<<"/90) [3]说服("<<player.getPersuasion()<<"/90)"<<endl;
		cout<<"[4]急救("<<player.getFirstAid()<<"/90) [5]闪避("<<player.getDodge()<<"/90)"<<endl;
		cout<<"[6]心理("<<player.getPsychology()<<"/90) [7]剑术("<<player.getSwordsmanship()<<"/90) [8]射击("<<player.getShooting()<<"/90)"<<endl;
		cout<<"[9]潜行("<<player.getStealth()<<"/90) [0]完成\n> ";
		int sk;cin>>sk;
		if(sk==0)break;
		cout<<"投入点数: ";
		int pt;cin>>pt;
		if(pt<=0)continue;

		int cur=0;
		switch(sk){
		case 1:cur=player.getScouting();break;
		case 2:cur=player.getListening();break;
		case 3:cur=player.getPersuasion();break;
		case 4:cur=player.getFirstAid();break;
		case 5:cur=player.getDodge();break;
		case 6:cur=player.getPsychology();break;
		case 7:cur=player.getSwordsmanship();break;
		case 8:cur=player.getShooting();break;
		case 9:cur=player.getStealth();break;
		default:continue;
		}
		int maxAdd=90-cur;
		if(maxAdd<=0){cout<<"该技能已达上限90!"<<endl;continue;}
		if(pt>maxAdd){cout<<"超过上限!最多加"<<maxAdd<<"点。"<<endl;pt=maxAdd;}
		if(pt>points)pt=points;

		switch(sk){
		case 1:player.setScouting(cur+pt);break;
		case 2:player.setListening(cur+pt);break;
		case 3:player.setPersuasion(cur+pt);break;
		case 4:player.setFirstAid(cur+pt);break;
		case 5:player.setDodge(cur+pt);break;
		case 6:player.setPsychology(cur+pt);break;
		case 7:player.setSwordsmanship(cur+pt);break;
		case 8:player.setShooting(cur+pt);break;
		case 9:player.setStealth(cur+pt);break;
		}
		points-=pt;
	}

	cout<<"\n=== 最终技能面板 ==="<<endl;
	player.showSkills();

	cout<<"\n[R]继续...";
	waitForKey();

	vector<Character::Snapshot> allies;

	act1NoticeBoard(player);

	act6Inn(player,allies);

	act10Night(player,allies);

	cout<<"\n========================================"<<endl;
	cout<<"          Demo演示结束"<<endl;
	cout<<"========================================"<<endl;
	waitForKey();

	cout<<"\n由于文本内容较多，在插入文本、文本实现阶段使用了ai辅助，文本内容都为个人编写。"<<endl;
	waitForKey();

	return 0;
}
