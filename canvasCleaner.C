#include "AtlasStyle.C"
#include "AtlasLabels.C"
#include <iostream>

void canvasCleaner(std::string card)
{
    TEnv env(TString(card).Data());

    gStyle->Reset();
    gROOT->Reset();
    SetAtlasStyle();

    int logx = 0;
    int logy = 1;

    TFile* file = TFile::Open(env.GetValue("file",""));
    TCanvas* canvas = (TCanvas*)file->Get(env.GetValue("name",""))->Clone();

    gPad->SetLogx(env.GetValue("logx",0));
    gPad->SetLogy(env.GetValue("logy",0));

    canvas->Modified();

    TObject *obj;
    
    TIter next(canvas->GetListOfPrimitives());

    int i = 1;

    while ((obj=next())) 
    {
    	cout << "Reading: " << obj->GetName() << endl;
    	if (obj->InheritsFrom("TH1")) 
	{
	    cout << "histo: " << obj->GetName() << endl;
            if(env.Defined("titlex")) ((TH1D*)obj)->GetXaxis()->SetTitle(env.GetValue("titlex",""));
            if(env.Defined("titley")) ((TH1D*)obj)->GetYaxis()->SetTitle(env.GetValue("titley",""));
            if(env.Defined("minx") && env.Defined("xmax")) ((TH1D*)obj)->GetXaxis()->SetLimits(env.GetValue("minx",0.),env.GetValue("maxx",1000));
            if(env.Defined("miny") && env.Defined("ymax")) ((TH1D*)obj)->GetYaxis()->SetRangeUser(env.GetValue("miny",0.01),env.GetValue("maxy",1000));
            if(env.Defined("linecolor")) ((TH1D*)obj)->SetLineColor((int)env.GetValue("linecolor",1));

            ((TH1D*)obj)->GetXaxis()->SetMoreLogLabels(env.GetValue("moreLogLabelsx",0)==1);
            ((TH1D*)obj)->GetXaxis()->SetNoExponent(env.GetValue("noExponentx",0)==1);


            i++;
    	}
    }

    //TLegend *legend = canvas->BuildLegend(0.62,0.6,0.9,0.85);

    TString atlas = env.GetValue("atlas","");
    double atlasx = env.GetValue("atlasx",0.2);
    double atlasy = env.GetValue("atlasy",0.85);

    if     (atlas=="Work in Progress") ATLASLabel(atlasx,atlasy,"Work in Progress");
    else if(atlas=="Internal")         ATLASLabel(atlasx,atlasy,"Internal");
    else if(atlas=="Preliminary")      ATLASLabel(atlasx,atlasy,"Preliminary");
    else if(atlas=="Simulation")       ATLASLabel(atlasx,atlasy,"Simulation");

    TLatex latex;
    latex.SetTextFont(42);
    latex.SetTextColor(1);
    latex.SetTextSize(0.045);
    latex.DrawLatexNDC(env.GetValue("latexx",0.6), env.GetValue("latexy",0.85), env.GetValue("latex","#sqrt{s} = 13 TeV, 36.1 fb^{-1}"));

    canvas->Print("outCanvas.pdf","pdf");
    TFile* outFile = new TFile("outCanvas.root","recreate");
    outFile->cd();
    canvas->Write();

}
