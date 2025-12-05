void CtG_draw() {
    // Other code...

    TFile *EFT = nullptr;
    TFile *EFT_p = nullptr;
    TH1D *h1 = nullptr;
    TH1D *h2 = nullptr;
    TH1D *h3 = nullptr;

    int CtG_0_04 = 1;
    int CtG = 1;
    int ph_pt = 1;

    TFile *SM = new TFile("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412194_CtB_0_CtG_0_CtW_0/PL1_412194_ptag4161_newcuts_for_expected_uncer_rel20binttgamma_nominal.root");

    //============================
    if (CtG_0_04 == 1) {
        EFT = new TFile("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412202_CtB_0_CtG_n1_CtW_0/PL1_412202_ptag4161_newcuts_for_expected_uncer_rel20binttgamma_nominal.root");
        EFT_p = new TFile("/eos/home-b/bbatool/EFT_sample_plots/TRUTH3/unfoldinputs/412216_CtB_0_CtG_p1_CtW_0/PL1_412216_ptag4161_newcuts_for_expected_uncer_rel20binttgamma_nominal.root");
    }

    if (ph_pt == 1) {
        h1 = (TH1D*)SM->Get("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
        h2 = (TH1D*)EFT->Get("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
        h3 = (TH1D*)EFT_p->Get("h_ph_ptNominal_ljet_truth_full_weighted_for_test_ttgamma_nominal");
    }

    //========================== ph eta ==============

    h1->Draw("hist");
}
