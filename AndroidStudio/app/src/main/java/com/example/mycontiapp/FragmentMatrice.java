package com.example.mycontiapp;

import android.os.Bundle;
import android.view.LayoutInflater;
import android.view.View;
import android.view.ViewGroup;
import android.widget.Button;
import android.widget.TextView;

import androidx.annotation.Nullable;
import androidx.fragment.app.Fragment;

public class FragmentMatrice extends Fragment {
    Button Patrat, Triunghi, Cerc, JocPong;
    TextView txtRES;
    @Nullable
    @Override
    public View onCreateView(LayoutInflater inflater, ViewGroup container,
                             Bundle savedInstanceState) {
        View view = inflater.inflate(R.layout.fragment_matrice, container, false);
        return view;
    }

    @Override
    public void onViewCreated(View view, @Nullable Bundle savedInstanceState) {
        super.onViewCreated(view, savedInstanceState);

        Patrat = view.findViewById(R.id.buttonPatrat);
        Triunghi = view.findViewById(R.id.buttonTriunghi);
        Cerc = view.findViewById(R.id.buttonCerc);
        JocPong = view.findViewById(R.id.buttonJocPong);
        txtRES = view.findViewById(R.id.txtResMatrix);

        Patrat.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View view) {
                if (getActivity() instanceof MainActivity) {
                    ((MainActivity) getActivity()).sendCommand("PATRAT", txtRES);
                }
            }
        });

        Triunghi.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View view) {
                if (getActivity() instanceof MainActivity) {
                    ((MainActivity) getActivity()).sendCommand("TRIUNGHI", txtRES);
                }
            }
        });

        Cerc.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View view) {
                if (getActivity() instanceof MainActivity) {
                    ((MainActivity) getActivity()).sendCommand("CERC", txtRES);
                }
            }
        });

        JocPong.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View view) {
                if (getActivity() instanceof MainActivity) {
                    ((MainActivity) getActivity()).sendCommand("PONG", txtRES);
                }
            }
        });
    }
}
