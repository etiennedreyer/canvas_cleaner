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
            if(env.GetValue("titlex","")!="") ((TH1D*)obj)->GetXaxis()->SetTitle(env.GetValue("titlex",""));
            if(env.GetValue("titley","")!="") ((TH1D*)obj)->GetYaxis()->SetTitle(env.GetValue("titley",""));

            ((TH1D*)obj)->GetXaxis()->SetMoreLogLabels(env.GetValue("moreLogLabelsx",0)==1);
            ((TH1D*)obj)->GetXaxis()->SetNoExponent(env.GetValue("noExponentx",0)==1);

            if(env.Defined("ymin") && env.Defined("ymax")) ((TH1D*)obj)->GetYaxis()->SetRangeUser(env.GetValue("ymin",0.01),env.GetValue("ymax",1000));

            i++;
    	}
    }

    //TLegend *legend = canvas->BuildLegend(0.62,0.6,0.9,0.85);

    ATLASLabel(0.2,0.85,"Preliminary");
    TLatex latex;
    latex.SetTextFont(42);
    latex.SetTextColor(1);
    latex.SetTextSize(0.045);
    latex.DrawLatexNDC(0.6, 0.85, "#sqrt{s} = 13 TeV, 36.1 fb^{-1}");

    canvas->Print("outCanvas.pdf","pdf");
    TFile* outFile = new TFile("outCanvas.root","recreate");
    outFile->cd();
    canvas->Write();

}
