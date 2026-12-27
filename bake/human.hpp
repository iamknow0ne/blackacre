// Generic humanoid rig shared by the hero and human enemies.
#pragma once
#include "sdf.hpp"
struct Body{float hip=25,thigh=12.2,shin=12.6,torso=15.5,neck=3.2,uarm=8.6,farm=8.2,shw=4.6,hipw=2.6;float bulk=1;};
struct Joints{V P,C,N,Hd,Sn,Sf,En,Ef,Hn,Hf,Kn,Kf,An,Af;M R,T,U,HM,Fn,Ff,FAn,FAf;float ftn,ftf;};
static Pose stand(){return{{"px",0},{"py",0},{"pz",0},{"lean",4},{"bend",0},{"twist",0},{"head",0},{"na",12},{"ne",22},{"nz",10},{"fa",4},{"fe",26},{"fz",10},{"nfx",-3.5f},{"nfy",2},{"nfr",0},{"ffx",3.5f},{"ffy",2},{"ffr",0},{"roll",0},{"wa",0},{"wo",0},{"alt",0},{"spin",0},{"wf",0}};}
static Joints solve(const Body&b,Pose&p){Joints j;j.R=mm(rotZ(-p["roll"]),rotY(-p["spin"]));j.P={p["px"],b.hip+p["py"],p["pz"]};
 j.T=mm(j.R,mm(rotZ(-p["lean"]),rotY(-p["twist"])));M H0=mm(j.R,rotZ(-p["lean"]*.4f));
 j.U=mm(j.T,rotZ(-p["bend"]));j.C=j.P+j.T.y*(b.torso*.5f)+j.U.y*(b.torso*.5f);j.N=j.C+j.U.y*(b.neck*.6f)+j.U.x*.4f;
 j.HM=mm(j.U,rotZ(p["lean"]*.6f+p["bend"]*.7f-p["head"]));j.Hd=j.N+j.HM.y*(b.neck*.9f+1.8f)+j.HM.x*.9f;
 auto arm=[&](float a,float e,float z,float sg,V&S,V&E,V&W,M&F){S=j.C+j.U.z*(b.shw*sg)-j.U.y*1.6f;M A=mm(j.U,mm(rotX(-z*sg),rotZ(a)));V d=A.y*-1;E=S+d*b.uarm;M B=mm(A,rotZ(e));F=B;W=E+B.y*-1*b.farm;};
 arm(p["na"],p["ne"],p["nz"],1,j.Sn,j.En,j.Hn,j.FAn);arm(p["fa"],p["fe"],p["fz"],-1,j.Sf,j.Ef,j.Hf,j.FAf);
 auto leg=[&](float x,float y,float sg,V&K,V&A){V h=j.P+H0.z*(b.hipw*sg);V t=j.P+mul(j.R,V{x-p["px"],y-j.P.y,sg*(b.hipw+.6f)-p["pz"]});A=ikEnd(h,t,b.thigh,b.shin);K=ik(h,A,b.thigh,b.shin,mul(j.R,V{1,.15f,.25f*sg}));};
 leg(p["nfx"],p["nfy"],1,j.Kn,j.An);leg(p["ffx"],p["ffy"],-1,j.Kf,j.Af);j.Fn=mm(j.R,rotZ(-p["nfr"]));j.Ff=mm(j.R,rotZ(-p["ffr"]));return j;}
// two-hand helper: place a hand at a world point by solving shoulder/elbow angles is skipped; prims take explicit points instead
static void aimArm(const Body&b,V S,V target,V&E,V&W,M&F,float elbowDown=1){W=ikEnd(S,target,b.uarm,b.farm);E=ik(S,W,b.uarm,b.farm,V{-.35f,-1*elbowDown,.3f});M m=along(E-W);F=m;}
