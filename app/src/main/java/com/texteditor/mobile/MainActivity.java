package com.texteditor.mobile;

import android.app.Activity;
import android.content.Context;
import android.content.Intent;
import android.content.SharedPreferences;
import android.graphics.Color;
import android.graphics.Typeface;
import android.net.Uri;
import android.os.Build;
import android.os.Bundle;
import android.os.Environment;
import android.os.Handler;
import android.os.Looper;
import android.provider.Settings;
import android.text.Editable;
import android.text.TextWatcher;
import android.util.Log;
import android.view.Gravity;
import android.view.Menu;
import android.view.MenuItem;
import android.view.View;
import android.view.ViewGroup;
import android.view.Window;
import android.view.WindowManager;
import android.view.inputmethod.InputConnection;
import android.webkit.WebChromeClient;
import android.webkit.WebSettings;
import android.webkit.WebView;
import android.widget.Button;
import android.widget.EditText;
import android.widget.FrameLayout;
import android.widget.HorizontalScrollView;
import android.widget.LinearLayout;
import android.widget.PopupMenu;
import android.widget.ProgressBar;
import android.widget.ScrollView;
import android.widget.TextView;
import android.widget.Toast;
import android.widget.Toolbar;

import java.io.BufferedReader;
import java.io.BufferedWriter;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.FileWriter;
import java.io.IOException;
import java.io.InputStreamReader;
import java.nio.charset.StandardCharsets;
import java.util.ArrayList;
import java.util.List;

public class MainActivity extends Activity {
    private EditText codeEditor;
    private TextView statusText;
    private File currentFile;
    private boolean isModified = false;
    private SharedPreferences prefs;
    private TerminalView terminalView;
    private FrameLayout rootLayout;
    private View editorPanel;
    private View terminalPanel;
    private boolean isTerminalVisible = false;
    private TerminalManager terminalManager;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        requestWindowFeature(Window.FEATURE_NO_TITLE);
        getWindow().setFlags(
            WindowManager.LayoutParams.FLAG_FULLSCREEN,
            WindowManager.LayoutParams.FLAG_FULLSCREEN
        );
        
        prefs = getSharedPreferences("texteditor", Context.MODE_PRIVATE);
        
        // Request storage permission for Android 11+
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.R) {
            if (!Environment.isExternalStorageManager()) {
                Intent intent = new Intent(Settings.ACTION_MANAGE_APP_ALL_FILES_ACCESS_PERMISSION);
                intent.setData(Uri.parse("package:" + getPackageName()));
                startActivity(intent);
            }
        }
        
        rootLayout = new FrameLayout(this);
        rootLayout.setLayoutParams(new FrameLayout.LayoutParams(
            FrameLayout.LayoutParams.MATCH_PARENT,
            FrameLayout.LayoutParams.MATCH_PARENT
        ));
        rootLayout.setBackgroundColor(Color.rgb(30, 30, 30));
        
        buildUI();
        setContentView(rootLayout);
        
        // Load last opened file or create new
        String lastFilePath = prefs.getString("last_file", "");
        if (!lastFilePath.isEmpty()) {
            File lastFile = new File(lastFilePath);
            if (lastFile.exists()) {
                openFile(lastFile);
            }
        }
    }
    
    private void buildUI() {
        // Main vertical layout
        LinearLayout mainLayout = new LinearLayout(this);
        mainLayout.setOrientation(LinearLayout.VERTICAL);
        mainLayout.setLayoutParams(new FrameLayout.LayoutParams(
            FrameLayout.LayoutParams.MATCH_PARENT,
            FrameLayout.LayoutParams.MATCH_PARENT
        ));
        
        // Toolbar
        LinearLayout toolbar = createToolbar();
        mainLayout.addView(toolbar, new LinearLayout.LayoutParams(
            LinearLayout.LayoutParams.MATCH_PARENT,
            dp(56)
        ));
        
        // Editor container
        FrameLayout editorContainer = new FrameLayout(this);
        editorContainer.setLayoutParams(new LinearLayout.LayoutParams(
            LinearLayout.LayoutParams.MATCH_PARENT,
            0,
            1.0f
        ));
        
        // Code editor
        codeEditor = new EditText(this);
        codeEditor.setLayoutParams(new FrameLayout.LayoutParams(
            FrameLayout.LayoutParams.MATCH_PARENT,
            FrameLayout.LayoutParams.MATCH_PARENT
        ));
        codeEditor.setBackgroundColor(Color.rgb(40, 44, 52));
        codeEditor.setTextColor(Color.rgb(200, 200, 200));
        codeEditor.setTypeface(Typeface.MONOSPACE);
        codeEditor.setTextSize(14);
        codeEditor.setGravity(Gravity.TOP | Gravity.START);
        codeEditor.setPadding(dp(16), dp(16), dp(16), dp(16));
        codeEditor.setHorizontallyScrolling(true);
        codeEditor.setMaxLines(Integer.MAX_VALUE);
        codeEditor.setInputType(android.text.InputType.TYPE_CLASS_TEXT | 
                                android.text.InputType.TYPE_TEXT_FLAG_MULTI_LINE |
                                android.text.InputType.TYPE_TEXT_FLAG_NO_SUGGESTIONS);
        codeEditor.setScrollbarFadingEnabled(false);
        
        // Text change listener
        codeEditor.addTextChangedListener(new TextWatcher() {
            @Override public void beforeTextChanged(CharSequence s, int start, int count, int after) {}
            @Override public void onTextChanged(CharSequence s, int start, int before, int count) {}
            @Override public void afterTextChanged(Editable s) {
                isModified = true;
                updateStatus();
            }
        });
        
        editorContainer.addView(codeEditor);
        
        // Terminal view (initially hidden)
        terminalView = new TerminalView(this);
        terminalView.setLayoutParams(new FrameLayout.LayoutParams(
            FrameLayout.LayoutParams.MATCH_PARENT,
            FrameLayout.LayoutParams.MATCH_PARENT
        ));
        terminalView.setVisibility(View.GONE);
        editorContainer.addView(terminalView);
        
        mainLayout.addView(editorContainer);
        
        // Status bar
        statusText = new TextView(this);
        statusText.setLayoutParams(new LinearLayout.LayoutParams(
            LinearLayout.LayoutParams.MATCH_PARENT,
            dp(24)
        ));
        statusText.setBackgroundColor(Color.rgb(50, 50, 50));
        statusText.setTextColor(Color.rgb(150, 150, 150));
        statusText.setTextSize(11);
        statusText.setPadding(dp(8), 0, dp(8), 0);
        statusText.setGravity(Gravity.CENTER_VERTICAL);
        
        mainLayout.addView(statusText);
        
        rootLayout.addView(mainLayout);
        
        updateStatus();
    }
    
    private LinearLayout createToolbar() {
        LinearLayout toolbar = new LinearLayout(this);
        toolbar.setOrientation(LinearLayout.HORIZONTAL);
        toolbar.setBackgroundColor(Color.rgb(45, 45, 48));
        toolbar.setGravity(Gravity.CENTER_VERTICAL);
        toolbar.setPadding(dp(8), 0, dp(8), 0);
        
        // Menu button
        Button menuBtn = createToolbarButton("☰");
        menuBtn.setOnClickListener(v -> showMainMenu());
        toolbar.addView(menuBtn);
        
        // File name
        TextView fileName = new TextView(this);
        fileName.setText(currentFile != null ? currentFile.getName() : "Untitled");
        fileName.setTextColor(Color.WHITE);
        fileName.setTextSize(16);
        fileName.setPadding(dp(16), 0, 0, 0);
        LinearLayout.LayoutParams fnParams = new LinearLayout.LayoutParams(
            0, LinearLayout.LayoutParams.WRAP_CONTENT, 1.0f
        );
        toolbar.addView(fileName, fnParams);
        
        // Run button
        Button runBtn = createToolbarButton("▶");
        runBtn.setOnClickListener(v -> runCurrentFile());
        toolbar.addView(runBtn);
        
        // Terminal toggle
        Button termBtn = createToolbarButton("⌨");
        termBtn.setOnClickListener(v -> toggleTerminal());
        toolbar.addView(termBtn);
        
        return toolbar;
    }
    
    private Button createToolbarButton(String text) {
        Button btn = new Button(this);
        btn.setText(text);
        btn.setTextSize(18);
        btn.setTextColor(Color.WHITE);
        btn.setBackgroundColor(Color.TRANSPARENT);
        btn.setPadding(dp(16), dp(8), dp(16), dp(8));
        return btn;
    }
    
    private void showMainMenu() {
        PopupMenu popup = new PopupMenu(this, rootLayout.findViewById(android.R.id.content));
        popup.getMenu().add(Menu.NONE, 1, 1, "New File");
        popup.getMenu().add(Menu.NONE, 2, 2, "Open File");
        popup.getMenu().add(Menu.NONE, 3, 3, "Save");
        popup.getMenu().add(Menu.NONE, 4, 4, "Save As");
        popup.getMenu().add(Menu.NONE, 5, 5, "Settings");
        
        popup.setOnMenuItemClickListener(item -> {
            switch (item.getItemId()) {
                case 1: newFile(); break;
                case 2: openFilePicker(); break;
                case 3: saveFile(); break;
                case 4: saveFileAs(); break;
                case 5: showSettings(); break;
            }
            return true;
        });
        
        popup.show();
    }
    
    private void newFile() {
        if (isModified) {
            Toast.makeText(this, "Please save current file first", Toast.LENGTH_SHORT).show();
            return;
        }
        codeEditor.setText("");
        currentFile = null;
        isModified = false;
        updateStatus();
    }
    
    private void openFilePicker() {
        Intent intent = new Intent(Intent.ACTION_GET_CONTENT);
        intent.setType("*/*");
        intent.addCategory(Intent.CATEGORY_OPENABLE);
        try {
            startActivityForResult(Intent.createChooser(intent, "Select File"), 1);
        } catch (Exception e) {
            Toast.makeText(this, "No file manager found", Toast.LENGTH_SHORT).show();
        }
    }
    
    @Override
    protected void onActivityResult(int requestCode, int resultCode, Intent data) {
        super.onActivityResult(requestCode, resultCode, data);
        if (requestCode == 1 && resultCode == RESULT_OK && data != null) {
            Uri uri = data.getData();
            if (uri != null) {
                try {
                    String content = readFromUri(uri);
                    codeEditor.setText(content);
                    currentFile = new File(uri.getPath());
                    isModified = false;
                    prefs.edit().putString("last_file", currentFile.getAbsolutePath()).apply();
                    updateStatus();
                } catch (Exception e) {
                    Toast.makeText(this, "Error opening file: " + e.getMessage(), Toast.LENGTH_LONG).show();
                }
            }
        }
    }
    
    private String readFromUri(Uri uri) throws IOException {
        StringBuilder content = new StringBuilder();
        try (BufferedReader reader = new BufferedReader(new InputStreamReader(
                getContentResolver().openInputStream(uri), StandardCharsets.UTF_8))) {
            String line;
            while ((line = reader.readLine()) != null) {
                content.append(line).append("\n");
            }
        }
        return content.toString();
    }
    
    private void saveFile() {
        if (currentFile == null) {
            saveFileAs();
            return;
        }
        
        try {
            BufferedWriter writer = new BufferedWriter(new FileWriter(currentFile));
            writer.write(codeEditor.getText().toString());
            writer.close();
            isModified = false;
            Toast.makeText(this, "File saved", Toast.LENGTH_SHORT).show();
            updateStatus();
        } catch (IOException e) {
            Toast.makeText(this, "Error saving: " + e.getMessage(), Toast.LENGTH_LONG).show();
        }
    }
    
    private void saveFileAs() {
        Toast.makeText(this, "Use terminal to save files with 'nano' or 'vim'", Toast.LENGTH_LONG).show();
        // For simplicity, we'll use the terminal for file operations
        toggleTerminal();
        if (terminalManager != null) {
            terminalManager.executeCommand("cd /sdcard && echo 'filename.txt' > temp_name && cat temp_name");
        }
    }
    
    private void runCurrentFile() {
        if (codeEditor.getText().length() == 0) {
            Toast.makeText(this, "No code to run", Toast.LENGTH_SHORT).show();
            return;
        }
        
        // Save to temp file and execute
        toggleTerminal();
        if (terminalManager != null) {
            String code = codeEditor.getText().toString();
            terminalManager.executeCommand("echo '" + code.replace("'", "'\\''") + "' > /sdcard/temp_script.sh");
            terminalManager.executeCommand("chmod +x /sdcard/temp_script.sh");
            terminalManager.executeCommand("/sdcard/temp_script.sh");
        }
    }
    
    private void toggleTerminal() {
        isTerminalVisible = !isTerminalVisible;
        
        if (isTerminalVisible) {
            if (terminalManager == null) {
                terminalManager = new TerminalManager(this, terminalView);
                terminalManager.start();
            }
            terminalView.setVisibility(View.VISIBLE);
            codeEditor.setVisibility(View.GONE);
        } else {
            terminalView.setVisibility(View.GONE);
            codeEditor.setVisibility(View.VISIBLE);
        }
    }
    
    private void showSettings() {
        Toast.makeText(this, "Settings: Use terminal for advanced config", Toast.LENGTH_SHORT).show();
        toggleTerminal();
    }
    
    private void updateStatus() {
        String status;
        if (currentFile != null) {
            status = currentFile.getAbsolutePath() + 
                     (isModified ? " ●" : "") + 
                     " | Lines: " + (codeEditor.getText().toString().split("\n").length);
        } else {
            status = "Untitled" + (isModified ? " ●" : "") + 
                     " | Lines: " + (codeEditor.getText().toString().split("\n").length);
        }
        statusText.setText(status);
    }
    
    private int dp(int value) {
        return Math.round(value * getResources().getDisplayMetrics().density);
    }
    
    @Override
    protected void onPause() {
        super.onPause();
        if (terminalManager != null) {
            terminalManager.pause();
        }
    }
    
    @Override
    protected void onResume() {
        super.onResume();
        if (terminalManager != null) {
            terminalManager.resume();
        }
    }
}
