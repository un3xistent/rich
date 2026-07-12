//FRANCESCO FERRO

#include <iostream>
#include <cstdlib>
#include <cmath>
#include <TCanvas.h>
#include <TEllipse.h>
#include <TH2F.h>
#include <TLegend.h>
#include <TColor.h>

#define SL 1024

typedef unsigned un;
typedef double* pdouble;

pdouble radius(double m, double p, pdouble n, un rad, double d)
	{
		un i;
		pdouble r;
		double beta = p/(std::sqrt((p*p) + (m*m)));
		if((r = (pdouble)(malloc(rad*sizeof(double)))) == NULL) return NULL;
		for(i = 0; i < rad; i++)
			{
				if(p > (m/(std::sqrt(((n[i]*n[i])-1)))))
					{
						*(r+i) = d * (std::sqrt((beta*beta*n[i]*n[i])-1));
					}
				else
					{
						*(r+i) =0;
					}
			}
		return r;
	}

void sim()
	{
		char in[SL];
		un rad,i;
		double beta,d,m,p,max_r=0;
		pdouble n,r; //refractive indexes and radius
		rad = std::atoi(Getline("\nWelcome to the RICH simulator. \nNumber of radiators: "));
		d = std::atof(Getline("\nDistance (in cm) between SiPM matrix and center of collisions: "));
		if((n = (pdouble)malloc(rad*sizeof(double))) == NULL)	goto MEM_ERR;
		if((r = (pdouble)malloc(rad*sizeof(double))) == NULL)	goto MEM_ERR;
		for(i = 0; i < rad; i++)
			{
				*(n+i) = std::atof(Getline(Form("\nPut in the refractive index of the %u radiator: ", (i+1))));
			}
		m = std::atof(Getline("\nMass (in GeV/c2) of the travelling particle: "));
		p = std::atof(Getline("\nMomentum (in GeV/c) of the travelling particle: "));
		r = radius(m,p,n,rad,d);
		for(i = 0; i < rad; i++)
			{
				cout<<"\n"<<(i+1)<<"' radiator produces a circle of radius: ";
				if(r[i] == 0)
					{
						cout<<"OUT OF RANGE.";
					}
				else
					{
						cout<<r[i] <<" cm.";
						if(r[i]>max_r) max_r=r[i];
					}
			}
		cout<<"\n";
		
		if(max_r > 0)
            {
                TCanvas *c1 = new TCanvas("c1", "RICH Rings Visualization", 800, 800);
                c1->SetFixedAspectRatio();
                double limit = max_r * 1.2;
                TH2F *frame = new TH2F("frame", "Cherenkov Rings Projection;X (cm);Y (cm)", 100, -limit, limit, 100, -limit, limit);
                frame->SetStats(0);
                frame->Draw();
                TLegend *leg = new TLegend(0.15, 0.75, 0.45, 0.88);
                leg->SetHeader("Radiators Index (n)", "C");
                int colori[] = { kBlue, kRed, kGreen+2, kOrange+1 };
                for(i = 0; i < rad; i++)
                    {
                        if(r[i] > 0)
                            {
                                TEllipse *cerchio = new TEllipse(0.0, 0.0, r[i], r[i]);
                                cerchio->SetFillStyle(0);
                                int colore_corrente = colori[i % 4];
                                cerchio->SetLineColor(colore_corrente);
                                cerchio->SetLineWidth(3);
                                cerchio->Draw("same");
                                
                                leg->AddEntry(cerchio, Form("Radiator %u: n = %.6f", i+1, n[i]), "l");
                            }
                    }
                leg->Draw();
                c1->Update();
            }
        free(n);
        free(r);
		
		
		
		return;
		MEM_ERR:
			cout<<"\nMemory error.\n";
			std::exit(EXIT_FAILURE);
	}
