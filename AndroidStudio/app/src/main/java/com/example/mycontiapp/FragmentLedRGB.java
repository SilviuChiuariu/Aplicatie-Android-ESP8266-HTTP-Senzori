package com.example.mycontiapp;

import android.os.Bundle;
import android.view.LayoutInflater;
import android.view.View;
import android.view.ViewGroup;
import android.widget.Button;
import android.widget.TextView;
import androidx.annotation.Nullable;
import androidx.fragment.app.Fragment;

public class FragmentLedRGB extends Fragment {
    Button redOn, greenOn, blueOn ;
    TextView txtRES;
    @Nullable
    @Override
    public View onCreateView(LayoutInflater inflater, ViewGroup container,
                             Bundle savedInstanceState) {
        View view = inflater.inflate(R.layout.fragment_rgb_led, container, false);
        return view;
    }

    @Override
    public void onViewCreated(View view, @Nullable Bundle savedInstanceState) {
        super.onViewCreated(view, savedInstanceState);

        redOn = view.findViewById(R.id.buttonRed);
        greenOn = view.findViewById(R.id.buttonGreen);
        blueOn = view.findViewById(R.id.buttonBlue);
        txtRES = view.findViewById(R.id.txtResRGB);

        redOn.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View view) {
                if (getActivity() instanceof MainActivity) {
                    ((MainActivity) getActivity()).sendCommand("RED", txtRES);
                }
            }
        });

        greenOn.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View view) {
                if (getActivity() instanceof MainActivity) {
                    ((MainActivity) getActivity()).sendCommand("GREEN", txtRES);
                }
            }
        });

        blueOn.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View view) {
                if (getActivity() instanceof MainActivity) {
                    ((MainActivity) getActivity()).sendCommand("BLUE", txtRES);
                }
            }
        });
    }
}
